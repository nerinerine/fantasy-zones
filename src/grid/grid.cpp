#include "grid.hpp"

#include "gen_color.hpp"

constexpr COLORREF WHITE = 0xffffffl;
constexpr double MIX_ALPHA = 0.25;

GridItem::GridItem(const RectF &hit_rect)
    : m_hit_rect(hit_rect), m_shadow_offset() {
    COLORREF border_color(genColor());
    COLORREF inner_color(mixColor(border_color, WHITE, MIX_ALPHA));
    m_border_pen = CreatePen(PS_INSIDEFRAME, BORDER, border_color);
    m_shadow_pen = CreatePen(PS_INSIDEFRAME, SHADOW_WIDTH, border_color);
    m_brush = CreateSolidBrush(inner_color);
}

HBRUSH &GridItem::oldBrush() {
    static HBRUSH val{};
    return val;
};
HPEN &GridItem::oldPen() {
    static HPEN val{};
    return val;
}