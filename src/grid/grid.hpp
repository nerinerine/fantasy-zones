#pragma once
#include <vector>

#include "../helper/stdafx.hpp"
#include <gdiplusenums.h>
#include <gdiplustypes.h>

class GridItem final {
  public:
    static constexpr int BORDER = 5;

    GridItem(const RectF &hit_rect);
    GridItem(const GridItem &) = delete;
    GridItem(GridItem &&);
    GridItem &operator=(const GridItem &) = delete;
    GridItem &operator=(GridItem &&);
    ~GridItem() = default;
    // 计算内部矩形
    [[nodiscard]] auto innerRect(const CRect &calc_area) const -> CRect;
    // 计算外部矩形
    [[nodiscard]] auto outerRect(const CRect &calc_area) const -> CRect;

    void draw(const CRect &calc_area, WTL::CPaintDC &hdc) const;

  private:
    double m_shadow_offset;
    RectF m_hit_rect;
    // 这俩类怎么是只能移动不能拷贝的啊（恼）
    // 我要报警了！
    // TMraii类给我写好了啊！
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
    static constexpr int SHADOW_STEP = 1;
    static constexpr int SHADOW_WIDTH = 1;
    static constexpr int SHADOW_SPACE = 8;
    static constexpr COLORREF COLOR = RGB(118, 159, 240);

    HilightRect(const CRect &rect);
    HilightRect(const HilightRect &) = delete;
    HilightRect(HilightRect &&);
    HilightRect &operator=(const HilightRect &) = delete;
    HilightRect &operator=(HilightRect &&);
    ~HilightRect() = default;

    void draw(WTL::CPaintDC &hdc);

  private:
    [[nodiscard]] std::vector<CPoint> calcPoints() const;
    CRect m_rect;
    double m_shadow_offset;
    CPen m_border_pen;
    CPen m_shadow_pen;
};