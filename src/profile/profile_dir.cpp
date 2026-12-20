#include "profile_dir.hpp"
#include <filesystem>
#include <ranges>

#include <spdlog/spdlog.h>

namespace fs = std::filesystem;
namespace stdr = std::ranges;
namespace stdv = std::ranges::views;

std::vector<std::wstring> getProfilesInDir(std::wstring_view dir_path_str) {
    std::error_code ec{};
    fs::path dir_path{ dir_path_str };
    if (!fs::is_directory(dir_path)) {
        fs::create_directory(dir_path);
        spdlog::warn("path not exist");
        return {};
    }

    auto ret = fs::directory_iterator(dir_path) |
               stdv::filter([](const fs::directory_entry &entry) {
                   return entry.is_regular_file() &&
                          entry.path().filename().wstring().ends_with(L".json");
               }) |
               stdv::transform([](const fs::directory_entry &entry) {
                   return entry.path().wstring();
               }) |
               stdr::to<std::vector<std::wstring>>();

    return ret;
}
