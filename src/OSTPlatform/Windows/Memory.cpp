#include "include/Memory.h"

#include "include/Log.h"

#include <windows.h>
#include <psapi.h>

#include <algorithm>

namespace OSTPlatform::Memory {

namespace {

bool IsReadableProtect(DWORD protect) {
    if ((protect & PAGE_GUARD) != 0 || (protect & PAGE_NOACCESS) != 0) {
        return false;
    }
    switch (protect & 0xFF) {
    case PAGE_READONLY:
    case PAGE_READWRITE:
    case PAGE_WRITECOPY:
    case PAGE_EXECUTE_READ:
    case PAGE_EXECUTE_READWRITE:
    case PAGE_EXECUTE_WRITECOPY:
        return true;
    default:
        return false;
    }
}

} // namespace

std::optional<ModuleImage> GetModuleImage(DynamicLibrary::ModuleHandle module) {
    MODULEINFO info{};
    if (!module || !GetModuleInformation(GetCurrentProcess(), reinterpret_cast<HMODULE>(module), &info, sizeof(info))) {
        OSTP_LOG_DEBUG("GetModuleImage(module={}) failed (error={})", module, GetLastError());
        return std::nullopt;
    }

    return ModuleImage{
        static_cast<uint8_t*>(info.lpBaseOfDll),
        static_cast<size_t>(info.SizeOfImage),
    };
}

std::vector<ReadableRegion> GetReadableRegions(const uint8_t* base, size_t size) {
    std::vector<ReadableRegion> regions;
    if (!base || size == 0) return regions;

    size_t offset = 0;
    while (offset < size) {
        const uint8_t* addr = base + offset;
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(addr, &mbi, sizeof(mbi)) == 0 || mbi.RegionSize == 0) {
            break;
        }

        const uintptr_t regionEnd = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
        const uintptr_t curAddr = reinterpret_cast<uintptr_t>(addr);
        const size_t remInRegion = regionEnd > curAddr ? static_cast<size_t>(regionEnd - curAddr) : 4096u;
        const size_t step = (std::min)(size - offset, remInRegion);
        if (step == 0) break;

        if (mbi.State == MEM_COMMIT && IsReadableProtect(mbi.Protect)) {
            if (!regions.empty() && regions.back().base + regions.back().size == addr) {
                regions.back().size += step;
            } else {
                regions.push_back({addr, step});
            }
        }
        offset += step;
    }

    return regions;
}

bool WriteExecutableByte(void* target, uint8_t value) {
    if (!target) {
        OSTP_LOG_WARN("WriteExecutableByte: target is null");
        return false;
    }

    DWORD oldProtect = 0;
    if (!VirtualProtect(target, 1, PAGE_EXECUTE_READWRITE, &oldProtect)) {
        OSTP_LOG_WARN("WriteExecutableByte(target={}) VirtualProtect(RWX) failed (error={})",
                      target, GetLastError());
        return false;
    }
    *static_cast<uint8_t*>(target) = value;

    DWORD ignored = 0;
    if (!VirtualProtect(target, 1, oldProtect, &ignored)) {
        OSTP_LOG_WARN("WriteExecutableByte(target={}) VirtualProtect(restore=0x{:X}) failed (error={})",
                      target, oldProtect, GetLastError());
        return false;
    }
    if (!FlushInstructionCache(GetCurrentProcess(), target, 1)) {
        OSTP_LOG_WARN("WriteExecutableByte(target={}) FlushInstructionCache failed (error={})",
                      target, GetLastError());
        return false;
    }
    return true;
}

} // namespace OSTPlatform::Memory
