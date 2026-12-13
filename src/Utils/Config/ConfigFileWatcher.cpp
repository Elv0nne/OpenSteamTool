#include "Hook/Hooks_Package.h"
#include "Utils/Config/Config.h"
#include "Utils/Config/LuaConfig.h"
#include "Utils/Config/LuaFileWatcher.h"
#include "Utils/Config/ConfigFileWatcher.h"
#include "Utils/Logging/Log.h"
#include "OSTPlatform/include/DirectoryWatch.h"
#include "OSTPlatform/include/Encoding.h"

#include <atomic>
#include <cctype>
#include <chrono>
#include <filesystem>
#include <string_view>
#include <thread>
#include <vector>

namespace ConfigFileWatcher {
namespace {

std::atomic<bool> g_running{false};
std::thread g_watcherThread;
std::string g_configPath;
std::string g_defaultLuaDir;

constexpr uint32_t kDebounceMs = 500;

bool SameFileName(std::string_view lhs, std::string_view rhs) {
    if (lhs.size() != rhs.size()) return false;
    for (size_t i = 0; i < lhs.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(lhs[i])) !=
            std::tolower(static_cast<unsigned char>(rhs[i]))) {
            return false;
        }
    }
    return true;
}

bool ContainsConfigChange(
    const std::vector<OSTPlatform::DirectoryWatch::Change>& changes,
    std::string_view targetFileName) {
    for (const auto& change : changes) {
        if (SameFileName(change.relativePath, targetFileName)) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> BuildLuaWatchDirs() {
    std::vector<std::string> watchDirs = Config::GetLuaPaths();
    watchDirs.push_back(g_defaultLuaDir);
    return watchDirs;
}

void RestartLuaWatcher() {
    std::vector<std::string> watchDirs = BuildLuaWatchDirs();

    LuaFileWatcher::Stop();
    LuaConfig::ReloadDirectories(watchDirs);
    LuaFileWatcher::Start(watchDirs);

    Hooks_Package::NotifyLicenseChanged();
    LOG_INFO("Lua directories refreshed after config reload: {}", static_cast<uint32_t>(watchDirs.size()));
}

void ReloadConfig() {
    LOG_INFO("Reloading config: {}", g_configPath);

    const Config::LoadResult result = Config::Load(g_configPath);
    if (!result.applied) {
        LOG_WARN("Config reload skipped; keeping previous valid config");
        return;
    }

    Log::ApplyConfigLevel();

    if (result.luaPathsChanged) {
        RestartLuaWatcher();
    }
}

void WatcherThread() {
    const std::filesystem::path configPath = OSTPlatform::Encoding::PathFromUtf8(g_configPath);
    const std::filesystem::path dirPath = configPath.parent_path();
    const std::string targetFileName = OSTPlatform::Encoding::PathToUtf8(configPath.filename());
    const std::string dirUtf8 = OSTPlatform::Encoding::PathToUtf8(dirPath);

    OSTPlatform::DirectoryWatch::Watch watch;
    if (!watch.Open(dirUtf8, 4096)) {
        LOG_WARN("Failed to open config watch directory: {}", dirUtf8);
        g_running = false;
        return;
    }
    if (!watch.IssueRead()) {
        watch.Cancel();
        g_running = false;
        return;
    }

    LOG_INFO("Watching config file: {}", g_configPath);

    OSTPlatform::DirectoryWatch::Watch* watchPtr = &watch;
    std::vector<OSTPlatform::DirectoryWatch::Watch*> watches{watchPtr};

    auto drainEvent = [&]() {
        bool changed = ContainsConfigChange(watch.Drain(), targetFileName);
        if (!watch.IssueRead()) {
            watch.Cancel();
        }
        return changed;
    };

    int consecutiveFailures = 0;
    while (g_running && watch.IsOpen()) {
        auto waitResult = OSTPlatform::DirectoryWatch::WaitAny(watches, 1000);

        if (!g_running) break;
        if (waitResult.status == OSTPlatform::DirectoryWatch::WaitStatus::Timeout) {
            consecutiveFailures = 0;
            continue;
        }
        if (waitResult.status == OSTPlatform::DirectoryWatch::WaitStatus::Failed) {
            if (++consecutiveFailures >= 5) {
                LOG_WARN("Config watcher stopping after repeated wait failures");
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            continue;
        }
        if (waitResult.status != OSTPlatform::DirectoryWatch::WaitStatus::Signaled) continue;
        consecutiveFailures = 0;

        bool changed = drainEvent();
        while (g_running && watch.IsOpen()) {
            auto debounceResult = OSTPlatform::DirectoryWatch::WaitAny(watches, kDebounceMs);
            if (!g_running) break;
            if (debounceResult.status != OSTPlatform::DirectoryWatch::WaitStatus::Signaled) break;
            changed = drainEvent() || changed;
        }

        if (changed) {
            ReloadConfig();
        }
    }

    g_running = false;
    watch.Cancel();
    LOG_INFO("Config watcher stopped");
}

} // namespace

void Start(const std::string& configPath, const std::string& defaultLuaDir) {
    if (g_running.exchange(true)) {
        LOG_WARN("Config watcher already running");
        return;
    }

    if (g_watcherThread.joinable()) {
        g_watcherThread.join();
    }

    g_configPath = configPath;
    g_defaultLuaDir = defaultLuaDir;
    g_watcherThread = std::thread(WatcherThread);
}

void Stop() {
    g_running = false;
    if (g_watcherThread.joinable()) {
        g_watcherThread.join();
    }
}

} // namespace ConfigFileWatcher
