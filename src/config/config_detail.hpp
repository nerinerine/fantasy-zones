#pragma once
#include "config.hpp"
#include "../grid/grid.hpp"

auto unwrapConfig(const Config &) -> const GridList &;
auto unwrapConfig(Config &) -> GridList &;

struct Config {
    GridList val;
};

// 有点不优雅...
// 但是就好像史掉在了地上
// 只要用餐巾纸裹住就可以捡起来一样
// 这点小小的妥协只要被包裹在封装中
// 就没有问题吧...大概
void ConfigDeleter::operator()(Config *cfg) noexcept {
    // NOLINTNEXTLINE
    delete cfg;
}