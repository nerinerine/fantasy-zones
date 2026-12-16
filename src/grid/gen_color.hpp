#pragma once
#include <atltypes.h>

auto genColor() -> COLORREF;
auto mixColor(COLORREF src, COLORREF dst, double alpha) -> COLORREF;