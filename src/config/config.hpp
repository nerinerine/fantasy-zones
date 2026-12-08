#pragma once
#include <string_view>
#include <memory>

struct Config;

auto loadConfig(const std::string_view path) -> std::unique_ptr<Config>;