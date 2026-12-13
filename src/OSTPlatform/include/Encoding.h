#pragma once

#include <filesystem>
#include <string>
#include <string_view>

namespace OSTPlatform::Encoding {

    std::string WideToUtf8(std::wstring_view value);
    std::wstring Utf8ToWide(std::string_view value);
    std::filesystem::path PathFromUtf8(std::string_view value);
    std::string PathToUtf8(const std::filesystem::path& path);

} // namespace OSTPlatform::Encoding
