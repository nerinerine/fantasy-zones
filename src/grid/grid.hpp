#pragma once
#include <vector>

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

    void draw(const CRect &calc_area, WTL::CPaintDC &hdc) const;

  private:
    double m_shadow_offset;
    RectF m_hit_rect;
    CPen m_border_pen;
    CBrush m_brush;
};

using GridList = std::vector<GridItem>;

class DrawHandle {
    // TODO: 重构为非单例模式
  public:
    static void startDraw(WTL::CPaintDC &hdc);
    static void endDraw(WTL::CPaintDC &hdc);

  private:
    static HBRUSH &oldBrush();
    static HPEN &oldPen();
};

class HilightRect {
  public:
    static constexpr int BORDER = GridItem::BORDER;
    static constexpr int SHADOW_STEP = GridItem::SHADOW_STEP;
    static constexpr int SHADOW_WIDTH = GridItem::SHADOW_WIDTH;
    static constexpr int SHADOW_SPACE = GridItem::SHADOW_SPACE;
    static constexpr COLORREF COLOR = 0x769ff0;

    HilightRect(const CRect &rect);

    void draw(WTL::CPaintDC &hdc);

  private:
    [[nodiscard]] std::vector<CPoint> calcPoints() const;
    CRect m_rect;
    double m_shadow_offset;
    CPen m_border_pen;
    CPen m_shadow_pen;
};