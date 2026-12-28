#include "default_profile.hpp"

#include <filesystem>
#include <fstream>

#include <spdlog/spdlog.h>

#include "../res/resource.h"
#include <windows.h>

constexpr auto PROFILE_DIR = L"./profile";
constexpr auto DEFAULT_PROFILE_NAME = L"default.json";

namespace {

// 此处引的是rsrc节的内容，不用拷贝是安全的
std::string_view loadDefaultProfileBin() {
    auto resource_handle = ::FindResource(nullptr,
                                          MAKEINTRESOURCEW(IDR_PROFILE),
                                          RT_RCDATA);

    if (!resource_handle) {
        return {};
    }

    auto data_handle = LoadResource(nullptr, resource_handle);
    auto data_pointer = static_cast<const char *>(LockResource(data_handle));

    auto size = SizeofResource(nullptr, resource_handle);

    if (!data_pointer || size <= 0) {
        return {};
    }

    return { data_pointer, size };
}
} // namespace

std::wstring createDefaultProfile() {
    const auto default_profile_bin = loadDefaultProfileBin();
    if (default_profile_bin.empty()) {
        spdlog::error("default profile resource is unavailable");
        return {};
    }

    std::error_code ec{};
    std::filesystem::create_directories(PROFILE_DIR, ec);
    if (ec) {
        spdlog::error("can't create profile directory");
        return {};
    }

    const auto default_profile_path = std::filesystem::path{ PROFILE_DIR } /
                                      DEFAULT_PROFILE_NAME;
    std::ofstream ofs{
        default_profile_path,
        // 应该是msvc标准库实现的原因，这两个enum被视为带符号int了
        // 总之不管那些有的没的了——fuck u microsoft！
        // NOLINTNEXTLINE (bugprone-signed-bitwise)
        std::ios::binary | std::ios::trunc
    };
    if (!ofs) {
        spdlog::error("can't create default profile");
        return {};
    }
    ofs.write(default_profile_bin.data(),
              static_cast<std::streamsize>(default_profile_bin.size()));
    if (!ofs) {
        spdlog::error("can't write default profile");
        return {};
    }
    return default_profile_path.wstring();
}