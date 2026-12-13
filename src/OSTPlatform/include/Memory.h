#pragma once

#include "include/DynamicLibrary.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace OSTPlatform::Memory {

    struct ModuleImage {
        uint8_t* base = nullptr;
        size_t size = 0;
    };

    struct ReadableRegion {
        const uint8_t* base = nullptr;
        size_t size = 0;
    };

    std::optional<ModuleImage> GetModuleImage(DynamicLibrary::ModuleHandle module);
    std::vector<ReadableRegion> GetReadableRegions(const uint8_t* base, size_t size);
    bool WriteExecutableByte(void* target, uint8_t value);

} // namespace OSTPlatform::Memory
