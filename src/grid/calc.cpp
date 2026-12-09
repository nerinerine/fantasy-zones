#include "grid.hpp"

#include <ranges>

namespace stdr = std::ranges;
namespace stdv = stdr::views;

namespace {
struct ShadowLineCtx {
    // 若将一侧的长宽视为一条“轨道”，点在轨道上的位置
    int pos;
    // 描述路径的矩形
    const CRect *path;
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

[[nodiscard]] std::vector<CPoint> HilightRect::calcPoints() const {
    const int lineCount = floor(
        static_cast<double>(m_rect.Width() + m_rect.Height()) / SHADOW_SPACE);
    std::vector<CPoint> points{};
    auto r_point = stdv::iota(0, lineCount) | stdv::transform([this](int i) {
                       const auto pos = static_cast<int>(i * SHADOW_SPACE +
                                                         m_shadow_offset);
                       return calc_shadow_line({ .pos = pos, .path = &m_rect });
                   }) |
                   stdv::join;

    return r_point | stdr::to<std::vector<CPoint>>();
}