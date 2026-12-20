#pragma once
#include "profile.hpp"
#include "../grid/grid.hpp"

auto unwrapProfile(const Profile &) -> const GridList &;
auto unwrapProfile(Profile &) -> GridList &;

struct Profile {
    GridList val;
};
