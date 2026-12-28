#pragma once
#include <vector>

#include <atltypes.h>
#include <atlbase.h>
#include <atlapp.h>
#include <atlgdi.h>

class GridItem final {
  public:
    static constexpr int BORDER = 5;
    static constexpr int AXIS_DIVISIONS = 10000;

    // 单位为对应视口的1/10000
    explicit GridItem(const CRect &hit_rect);
    GridItem(const GridItem &) = delete;
    GridItem(GridItem &&) noexcept;
    GridItem &operator=(const GridItem &) = delete;
    GridItem &operator=(GridItem &&) noexcept;
    ~GridItem() = default;
    // 计算内部矩形
    [[nodiscard]] auto innerRect(const CRect &calc_area) const -> CRect;
    // 计算外部矩形
    [[nodiscard]] auto outerRect(const CRect &calc_area) const -> CRect;

    void draw(const CRect &calc_area, WTL::CDCHandle hdc) const;

  private:
    CRect m_hit_rect;
    // 这俩类怎么是只能移动不能拷贝的啊（恼）
    // 我要报警了！
    // TMraii类给我写好了啊！
    WTL::CPen m_border_pen;
    WTL::CBrush m_brush;
};

using GridList = std::vector<GridItem>;

class DrawHandle {
  public:
    explicit DrawHandle(WTL::CDCHandle);
    DrawHandle(const DrawHandle &) = delete;
    DrawHandle(DrawHandle &&) = delete;
    DrawHandle &operator=(const DrawHandle &) = delete;
    DrawHandle &operator=(DrawHandle &&) = delete;
    ~DrawHandle();

  private:
    WTL::CDCHandle m_hdc;
    HBRUSH m_oldBrush;
    HPEN m_oldPen;
};