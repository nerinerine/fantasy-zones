#include "grid.hpp"

#include <ranges>
#include <cmath>

#include "gen_color.hpp"

namespace stdr = std::ranges;
namespace stdv = stdr::views;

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
    return { static_cast<LONG>(m_hit_rect.GetLeft() *
                               static_cast<REAL>(calc_area.left)),
             static_cast<LONG>(m_hit_rect.GetTop() *
                               static_cast<REAL>(calc_area.top)),
             static_cast<LONG>(m_hit_rect.GetRight() *
                               static_cast<REAL>(calc_area.right)),
             static_cast<LONG>(m_hit_rect.GetBottom() *
                               static_cast<REAL>(calc_area.bottom)) };
}

HBRUSH &GridItem::oldBrush() {
    static HBRUSH val{};
    return val;
};
HPEN &GridItem::oldPen() {
    static HPEN val{};
    return val;
}

void GridItem::startDraw(WTL::CPaintDC &hdc) {
    oldBrush() = static_cast<HBRUSH>(
        SelectObject(hdc, GetStockObject(DC_BRUSH)));
    oldPen() = static_cast<HPEN>(SelectObject(hdc, GetStockObject(DC_PEN)));
}
void GridItem::endDraw(WTL::CPaintDC &hdc) {
    SelectObject(hdc, oldBrush());
    SelectObject(hdc, oldPen());
}

void GridItem::drawGrid(const CRect &calc_area, WTL::CPaintDC &hdc) const {
    hdc.SelectPen(m_border_pen);
    hdc.SelectBrush(m_brush);
    hdc.Rectangle(outerRect(calc_area));
}

struct ShadowLineCtx {
    // 若将一侧的长宽视为一条“轨道”，点在轨道上的位置
    int pos;
    // 描述路径的矩形
    CRect *path;
};

std::array<CPoint, 2> calc_shadow_line(const ShadowLineCtx &ctx) {
    const auto &pos = ctx.pos;
    const auto &path = ctx.path;
    const auto w = path->Width();
    const auto h = path->Height();
    const auto &x = path->left;
    const auto &y = path->top;

    const auto x1 = pos > w ? x + w : w + pos;
    const auto y1 = pos > w ? pos - w + y : y;

    const auto x2 = pos > h ? pos - h + x : x;
    const auto y2 = pos > h ? y + h : y + pos;

    return { CPoint{ x1, y1 }, CPoint{ x2, y2 } };
}

[[nodiscard]] std::vector<CPoint> GridItem::calcPoints(
    const CRect &calc_area) const {
    auto inner = innerRect(calc_area);
    const int lineCount = floor(
        static_cast<double>(inner.Width() + inner.Height()) / SHADOW_SPACE);
    std::vector<CPoint> points{};
    auto r_point = stdv::iota(0, lineCount) |
                   stdv::transform([this, &inner](int i) {
                       const auto pos = static_cast<int>(i * SHADOW_SPACE +
                                                         m_shadow_offset);
                       return calc_shadow_line({ .pos = pos, .path = &inner });
                   }) |
                   stdv::join;

    return r_point | stdr::to<std::vector<CPoint>>();
}

void GridItem::hilightGrid(const CRect &calc_area, WTL::CPaintDC &hdc) {
    // 绘制外框
    hdc.SelectPen(m_border_pen);
    hdc.SelectStockBrush(NULL_BRUSH);
    hdc.Rectangle(outerRect(calc_area));

    // 绘制内部
    auto points = calcPoints(calc_area);
    std::vector<DWORD> point_counts(points.size() / 2, 2ul);
    hdc.PolyPolyline(points.data(),
                     point_counts.data(),
                     static_cast<int>(point_counts.size()));

    // 递增偏移
    m_shadow_offset = std::fmod(m_shadow_offset + 1, SHADOW_SPACE);
}