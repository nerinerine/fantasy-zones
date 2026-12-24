#include "main_frame.hpp"

#include <algorithm>
#include <ranges>
#include <functional>
#include <gsl/util>

#include "../profile/profile_detail.hpp"
#include "../desktop_info/atlinfo.hpp"

namespace stdr = std::ranges;
namespace stdv = stdr::views;

constexpr int HIT_BOX_SIZE = 15;

#include "../helper/defer/import.hpp"
void MainFrame::DoPaint(HDC hdc, RECT rect) {
    const auto &grids = unwrapProfile(*m_profile);

    DrawHandle draw_handle{ hdc };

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
        stdv::zip(grids, stdv::iota(0)) |
        stdv::filter([&mouse_hit_box, &win_area](const auto &i) {
            return !(std::get<0>(i).outerRect(win_area) & mouse_hit_box)
                        .IsRectEmpty();
        }) |
        stdv::transform([](const auto &i) { return std::get<1>(i); }) |
        stdr::to<std::set<size_t>>();

    if (m_ctrl_state->pushing) {
        m_selected_grids.insert_range(hit_grids);
    } else {
        m_selected_grids = std::move(hit_grids);
    }

    auto hit_rects = m_selected_grids |
                     stdv::transform([&win_area, &grids](const auto &item) {
                         return grids.at(item).outerRect(win_area);
                     });

    auto display_rect = stdr::fold_left_first(hit_rects, std::bit_or<CRect>{});

    // 绘制背景
    stdr::for_each(grids, [&win_area, &hdc](const GridItem &i) {
        i.draw(win_area, hdc);
    });

    // 绘制高亮
    display_rect.and_then(
        [this, &hdc](const CRect &merged_grid) -> std::optional<CRect> {
            m_hilight = merged_grid;
            m_hilight.draw(hdc);
            return std::nullopt;
        });

    return;
}
#include "../helper/defer/undef.hpp"
