#pragma once
#include "config.hpp"
#include "../grid/grid.hpp"

auto unwrapConfig(const Config &) -> const GridList &;
auto unwrapConfig(Config &) -> GridList &;

struct Config {
    GridList val;
};