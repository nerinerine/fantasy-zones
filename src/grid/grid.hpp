#pragma once
#include <vector>
#include <string_view>
#include "../helper/stdafx.hpp"
#include <gdiplusenums.h>
#include <gdiplustypes.h>

struct GridItem {
    static constexpr int BORDER = 5;
    RectF hit_rect{};

    COLORREF col{};
    // 计算内部矩形
    [[nodiscard]] auto innerRect(const CRect &calc_area) const -> CRect;
    // 计算外部矩形
    [[nodiscard]] auto outerRect(const CRect &calc_area) const -> CRect;

    void drawBorder(WTL::CDCHandle) const;
    void drawInner(WTL::CDCHandle) const;
    void drawShadow(WTL::CDCHandle) const;
};

using GridList = std::vector<GridItem>;

auto loadConfig(const std::string_view path) -> GridList;