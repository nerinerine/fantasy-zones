#pragma once
#include <string_view>
#include <memory>

struct Profile;

struct ProfileDeleter {
    void operator()(Profile *cfg) noexcept;
};

using ProfileHandle = std::unique_ptr<Profile, ProfileDeleter>;

auto loadProfile(const std::wstring_view path) -> ProfileHandle;
