#include "grid.hpp"

#include <ranges>

namespace stdr = std::ranges;
namespace stdv = stdr::views;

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

namespace {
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
} // namespace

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