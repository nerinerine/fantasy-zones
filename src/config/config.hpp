#pragma once
#include <string_view>
#include <memory>

struct Config;

struct ConfigDeleter {
    void operator()(Config *cfg) noexcept;
};

using ConfigHandle = std::unique_ptr<Config, ConfigDeleter>;

auto loadConfig(const std::wstring_view path) -> ConfigHandle;