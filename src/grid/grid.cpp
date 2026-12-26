#include "grid.hpp"

#include "gen_color.hpp"

constexpr COLORREF WHITE = 0xffffffl;
constexpr double MIX_ALPHA = 0.25;

namespace {
// 将axis_length视为AXIS_DIVISIONS长，求axis_units对应的实际长度
LONG axisUnitsToLength(LONG axis_units, LONG axis_length) {
    constexpr auto AXIS_DIVISIONS = GridItem::AXIS_DIVISIONS;
    const auto undivided_length = static_cast<std::int64_t>(axis_units) *
                                  axis_length;

    // 以防你不知道这里加上了AXIS_DIVISIONS / 2是为了四舍五入
    const auto ret = (undivided_length + AXIS_DIVISIONS / 2) / AXIS_DIVISIONS;
    return static_cast<LONG>(ret);
}
} // namespace

GridItem::GridItem(const CRect &hit_rect) : m_hit_rect(hit_rect) {
    COLORREF border_color(genColor());
    COLORREF inner_color(mixColor(border_color, WHITE, MIX_ALPHA));
    m_border_pen = CreatePen(PS_INSIDEFRAME, BORDER, border_color);
    m_brush = CreateSolidBrush(inner_color);
}

GridItem::GridItem(GridItem &&rhs) noexcept
    : m_hit_rect(rhs.m_hit_rect), m_border_pen(nullptr), m_brush(nullptr) {
    m_border_pen.Attach(rhs.m_border_pen.Detach());
    m_brush.Attach(rhs.m_brush.Detach());
}

GridItem &GridItem::operator=(GridItem &&rhs) noexcept {
    if (this == &rhs) {
        return *this;
    }
    m_hit_rect = rhs.m_hit_rect;
    m_border_pen.Attach(rhs.m_border_pen.Detach());
    m_brush.Attach(rhs.m_brush.Detach());
    return *this;
}

[[nodiscard]] auto GridItem::innerRect(const CRect &calc_area) const -> CRect {
    CRect ret = outerRect(calc_area);
    ret.InflateRect(-BORDER, -BORDER);
    if (ret.Width() < 0) {
        ret.right = ret.left;
    }
    if (ret.Height() < 0) {
        ret.bottom = ret.top;
    }
    return ret;
}

[[nodiscard]] auto GridItem::outerRect(const CRect &calc_area) const -> CRect {
    return {
        calc_area.left + axisUnitsToLength(m_hit_rect.left, calc_area.Width()),
        calc_area.top + axisUnitsToLength(m_hit_rect.top, calc_area.Height()),
        calc_area.left + axisUnitsToLength(m_hit_rect.right, calc_area.Width()),
        calc_area.top + axisUnitsToLength(m_hit_rect.bottom, calc_area.Height())
    };
}

void GridItem::draw(const CRect &calc_area, WTL::CDCHandle hdc) const {
    hdc.SelectPen(m_border_pen);
    hdc.SelectBrush(m_brush);
    hdc.Rectangle(outerRect(calc_area));
}