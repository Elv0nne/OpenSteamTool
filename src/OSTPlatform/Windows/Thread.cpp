#include "include/Thread.h"

#include "include/Log.h"

#include <windows.h>

#include <memory>

namespace OSTPlatform::Thread {

NativeThreadHandle CurrentNativeThreadHandle() {
    return GetCurrentThread();
}

bool StartDetached(std::function<uint32_t()> entry) {
    if (!entry) {
        OSTP_LOG_WARN("StartDetached: entry is empty");
        return false;
    }

    auto* heapEntry = new std::function<uint32_t()>(std::move(entry));
    HANDLE thread = CreateThread(
        nullptr,
        0,
        [](void* param) -> DWORD {
            std::unique_ptr<std::function<uint32_t()>> fn(static_cast<std::function<uint32_t()>*>(param));
            return static_cast<DWORD>((*fn)());
        },
        heapEntry,
        0,
        nullptr);
    if (!thread) {
        OSTP_LOG_WARN("CreateThread failed (error={})", GetLastError());
        delete heapEntry;
        return false;
    }
    CloseHandle(thread);
    return true;
}

bool StartDetachedPinned(const void* codeAddress, std::function<uint32_t()> entry) {
    if (!entry) {
        OSTP_LOG_WARN("StartDetachedPinned: entry is empty");
        return false;
    }

    HMODULE pinned = nullptr;
    if (codeAddress &&
        !GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            static_cast<LPCWSTR>(codeAddress),
            &pinned)) {
        OSTP_LOG_WARN("GetModuleHandleExW failed (error={})", GetLastError());
        pinned = nullptr;
    }

    struct PinnedEntry {
        std::function<uint32_t()> entry;
        HMODULE pinned = nullptr;
    };

    auto* payload = new PinnedEntry{std::move(entry), pinned};
    HANDLE thread = CreateThread(
        nullptr,
        0,
        [](void* param) -> DWORD {
            auto* data = static_cast<PinnedEntry*>(param);
            const uint32_t rc = data->entry();
            HMODULE mod = data->pinned;
            delete data;
            if (mod) {
                FreeLibraryAndExitThread(mod, static_cast<DWORD>(rc));
            }
            return static_cast<DWORD>(rc);
        },
        payload,
        0,
        nullptr);
    if (!thread) {
        OSTP_LOG_WARN("CreateThread failed (error={})", GetLastError());
        delete payload;
        if (pinned) FreeLibrary(pinned);
        return false;
    }
    CloseHandle(thread);
    return true;
}

} // namespace OSTPlatform::Thread
