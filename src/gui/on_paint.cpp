#include "main_frame.hpp"

#include <algorithm>
#include <ranges>
#include <functional>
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

    CRect win_area{};
    GetClientRect(win_area);

    // 计算高亮的大小
    auto mouse_pos = getMousePos();
    ScreenToClient(&mouse_pos);

    const CRect mouse_hit_box{ mouse_pos.x - HIT_BOX_SIZE,
                               mouse_pos.y - HIT_BOX_SIZE,
                               mouse_pos.x + HIT_BOX_SIZE,
                               mouse_pos.y + HIT_BOX_SIZE };

    auto hit_grids =
        grids | stdv::filter([&mouse_hit_box, &win_area](const GridItem &i) {
            return !(i.outerRect(win_area) & mouse_hit_box).IsRectEmpty();
        });

    auto hit_rects = hit_grids |
                     stdv::transform([&win_area](const GridItem &item) {
                         return item.outerRect(win_area);
                     });

    auto work_area = getWorkArea();

    auto target_rects = hit_grids |
                        stdv::transform([&work_area](const GridItem &item) {
                            return item.outerRect(work_area);
                        });

    auto display_rect = stdr::fold_left_first(hit_rects, std::bit_or<CRect>{});

    m_target_area = stdr::fold_left_first(target_rects, std::bit_or<CRect>{});

    // 绘制背景
    stdr::for_each(grids, [&win_area, &dc](const GridItem &i) {
        i.draw(win_area, dc);
    });

    // 绘制高亮
    display_rect.and_then(
        [this, &dc](const CRect &merged_grid) -> std::optional<CRect> {
            m_hilight = merged_grid;
            m_hilight.draw(dc);
            return std::nullopt;
        });

    // TODO: 缓存背景

    return 0;
}
#include "../helper/defer/undef.hpp"