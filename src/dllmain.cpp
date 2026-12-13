#include "dllmain.h"
#include "Hook/HookManager.h"
#include "Utils/Config/ConfigFileWatcher.h"
#include "Utils/Config/LuaFileWatcher.h"
#include "Utils/CloudRedirect/CloudRedirectHost.h"
#include "Utils/SteamMetadata/IPCLoader.h"
#include "Utils/SteamMetadata/PatternLoader.h"
#include "Utils/SteamMetadata/SteamDiagnostics.h"
#include "OSTPlatform/include/DynamicLibrary.h"
#include "OSTPlatform/include/Encoding.h"
#include "OSTPlatform/include/Thread.h"

#include <windows.h>

namespace {
std::atomic<bool> g_shuttingDown{false};
std::atomic<bool> g_hooksInstalled{false};
}

// prepare key runtime paths.
bool InitializeSteamComponents(OSTPlatform::DynamicLibrary::ModuleHandle selfModule)
{
    std::filesystem::path steamDir = OSTPlatform::DynamicLibrary::GetModuleDirectory(selfModule);
    if (steamDir.empty()) {
        steamDir = OSTPlatform::Encoding::PathFromUtf8(
            OSTPlatform::DynamicLibrary::GetCurrentDirectoryPath());
    }
    if (steamDir.empty()) {
        return false;
    }

    const std::filesystem::path steamclientFile = steamDir / L"steamclient64.dll";
    const std::filesystem::path steamUIFile     = steamDir / L"steamui.dll";
    const std::filesystem::path diversionFile   = steamDir / L"bin" / L"diversion.dll";
    const std::filesystem::path luaDirPath      = steamDir / L"config" / L"lua";
    const std::filesystem::path configFile      = steamDir / L"opensteamtool.toml";

    SteamInstallPath = OSTPlatform::Encoding::PathToUtf8(steamDir);
    SteamclientPath  = OSTPlatform::Encoding::PathToUtf8(steamclientFile);
    SteamUIPath      = OSTPlatform::Encoding::PathToUtf8(steamUIFile);
    DiversionPath    = OSTPlatform::Encoding::PathToUtf8(diversionFile);
    LuaDir           = OSTPlatform::Encoding::PathToUtf8(luaDirPath);
    ConfigPath       = OSTPlatform::Encoding::PathToUtf8(configFile);

    client_hModule = OSTPlatform::DynamicLibrary::Load(steamclientFile);
    if (!client_hModule) {
        LOG_ERROR("Load steamclient64.dll failed: {} (err={})",
                  SteamclientPath, OSTPlatform::DynamicLibrary::GetLastErrorCode());
        return false;
    }
    LOG_INFO("Loaded steamclient64.dll from {}", SteamclientPath);

    ui_hModule = OSTPlatform::DynamicLibrary::Load(steamUIFile);
    if (!ui_hModule) {
        LOG_ERROR("Load failed for steamui.dll: err={}", OSTPlatform::DynamicLibrary::GetLastErrorCode());
        return false;
    }
    return true;
}

// All initialisation that touches the filesystem, loads modules, scans
// memory, or installs detours runs here on a worker thread — we MUST NOT do
// any of that from inside DllMain (loader lock).
static uint32_t InitThread(OSTPlatform::DynamicLibrary::ModuleHandle selfModule) {
    Log::Init(selfModule);
    LOG_INFO("OpenSteamTool init thread started");

    if (g_shuttingDown.load(std::memory_order_acquire)) {
        return 0;
    }

    if (!InitializeSteamComponents(selfModule)) {
        LOG_ERROR("InitializeSteamComponents failed");
        return 1;
    }

    if (g_shuttingDown.load(std::memory_order_acquire)) {
        return 0;
    }

    Config::Load(ConfigPath);
    Log::InitModules();
    Log::InstallPlatformLogSink();
    SteamDiagnostics::Initialize(SteamclientPath, SteamUIPath);

    // Load pattern files for steamclient64.dll and steamui.dll.
    // Each call computes the SHA-256 of the DLL on disk, checks the local
    // cache, and downloads from GitHub if needed.  Both calls are synchronous
    // but run on this worker thread, never under the loader lock.
    PatternLoader::Load(ui_hModule, SteamUIPath, "steamui");
    PatternLoader::Load(client_hModule, SteamclientPath, "steamclient");

    // IPC method metadata (funcHash, fencepost, argc, ...)
    IPCLoader::Load(SteamclientPath);

    if (g_shuttingDown.load(std::memory_order_acquire)) {
        return 0;
    }

    std::vector<std::string> watchDirs = Config::GetLuaPaths();
    watchDirs.push_back(LuaDir);
    for (const auto& dir : watchDirs)
        LuaConfig::ParseDirectory(dir);

    LuaFileWatcher::Start(watchDirs);
    ConfigFileWatcher::Start(ConfigPath, LuaDir);

    SteamUI::CoreHook();
    SteamClient::CoreHook();
    g_hooksInstalled.store(true, std::memory_order_release);

    if (g_shuttingDown.load(std::memory_order_acquire)) {
        return 0;
    }

    // Surface any functions that FindPattern() could not locate.
    PatternLoader::ReportMissingFunctions();

    // Optional Steam Cloud save redirection (CloudRedirect). No-op unless
    // [cloud].enabled is set and cloud_redirect.dll is present.
    CloudRedirectHost::Initialize(SteamInstallPath.c_str());

    LOG_INFO("OpenSteamTool init complete");
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD dwReason, PVOID pvReserved)
{
    if (dwReason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        // Pin the module refcount for the detached worker lifetime and release it
        // via FreeLibraryAndExitThread so an early FreeLibrary cannot unmap code
        // while InitThread is still executing.
        OSTPlatform::Thread::StartDetachedPinned(
            reinterpret_cast<const void*>(&DllMain),
            [module = reinterpret_cast<OSTPlatform::DynamicLibrary::ModuleHandle>(hModule)] {
                return InitThread(module);
            });
    }
    else if (dwReason == DLL_PROCESS_DETACH)
    {
        g_shuttingDown.store(true, std::memory_order_release);
        if (pvReserved != nullptr) {
            // Process is terminating: never join threads, lock mutexes, or log under Loader Lock.
            return TRUE;
        }

        ConfigFileWatcher::Stop();
        LuaFileWatcher::Stop();
        if (g_hooksInstalled.exchange(false, std::memory_order_acq_rel)) {
            SteamUI::CoreUnhook();
            SteamClient::CoreUnhook();
        }
        CloudRedirectHost::Shutdown();
    }

    return TRUE;
}
