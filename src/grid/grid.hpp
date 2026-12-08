#pragma once
#include <vector>
#include <string_view>
#include "../helper/stdafx.hpp"
#include <gdiplusenums.h>
#include <gdiplustypes.h>

class GridItem {
  public:
    static constexpr int BORDER = 5;
    static constexpr int SHADOW_STEP = 1;
    static constexpr int SHADOW_WIDTH = 1;
    static constexpr int SHADOW_SPACE = 8;
    GridItem(const RectF &hit_rect);
    // 计算内部矩形
    [[nodiscard]] auto innerRect(const CRect &calc_area) const -> CRect;
    // 计算外部矩形
    [[nodiscard]] auto outerRect(const CRect &calc_area) const -> CRect;

    static void startDraw(WTL::CPaintDC &hdc);
    static void endDraw(WTL::CPaintDC &hdc);

    void drawGrid(const CRect &calc_area, WTL::CPaintDC &hdc) const;
    void hilightGrid(const CRect &calc_area, WTL::CPaintDC &hdc);

  private:
    [[nodiscard]] std::vector<CPoint> calcPoints(const CRect &calc_area) const;
    static HBRUSH &oldBrush();
    static HPEN &oldPen();
    double m_shadow_offset;
    RectF m_hit_rect;
    CPen m_border_pen;
    CPen m_shadow_pen;
    CBrush m_brush;
};

using GridList = std::vector<GridItem>;

auto loadConfig(const std::string_view path) -> GridList;