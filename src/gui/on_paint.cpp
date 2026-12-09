#include "main_frame.hpp"

#include <algorithm>
#include <ranges>
#include <gsl/util>

#include "../config/config_detail.hpp"
#include "../desktop_info/atlinfo.hpp"

namespace stdr = std::ranges;
namespace stdv = stdr::views;

constexpr int HIT_BOX_SIZE = 15;

#include "../helper/defer/import.hpp"
LRESULT MainFrame::onPaint(HDC hdc) {
    const auto &grids = unwrapConfig(*m_config);
    WTL::CPaintDC dc{ m_hWnd };

    DrawHandle::startDraw(dc);
    DEFER([&dc]() { DrawHandle::endDraw(dc); });

    CRect area{};
    GetWindowRect(area);

    // 绘制背景
    stdr::for_each(grids,
                   [&area, &dc](const GridItem &i) { i.draw(area, dc); });

    // 计算高亮的大小
    // const auto mouse_pos = getMousePos();

    // const CRect mouse_hit_box{ mouse_pos.x - HIT_BOX_SIZE,
    //                            mouse_pos.y - HIT_BOX_SIZE,
    //                            mouse_pos.x + HIT_BOX_SIZE,
    //                            mouse_pos.y + HIT_BOX_SIZE };

    // auto hit_rects =
    //     grids | stdv::filter([&mouse_hit_box, &area](const GridItem &i) {
    //         return !(i.outerRect(area) & mouse_hit_box).IsRectEmpty();
    //     }) |
    //     stdv::transform(
    //         [&area](const GridItem &item) { return item.outerRect(area); });

    // auto merged_grid = stdr::fold_left_first(hit_rects,
    //                                          [](const CRect &lhs,
    //                                             const CRect &rhs) {
    //                                              return lhs | rhs;
    //                                          });

    // merged_grid.and_then(
    //     [&dc](const CRect &merged_grid) -> std::optional<CRect> {
    //         HilightRect hilight{ merged_grid };
    //         hilight.draw(dc);
    //         return std::nullopt;
    //     });

    // TODO: 缓存背景

    return 0;
}
#include "../helper/defer/undef.hpp"