#include "main_frame.hpp"

#include <algorithm>
#include <ranges>

#include "../profile/profile_detail.hpp"
#include "../desktop_info/atlinfo.hpp"

#include "../helper/set_point_window_pos.hpp"

namespace stdr = std::ranges;
namespace stdv = stdr::views;

LRESULT MainFrame::onSubmit(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    const auto &grids = unwrapProfile(*m_profile);
    auto work_area = getWorkArea();

    auto target_rects = m_selected_grids |
                        stdv::transform([&grids, &work_area](const auto &item) {
                            return grids.at(item).outerRect(work_area);
                        });

    auto target_area = stdr::fold_left_first(target_rects,
                                             std::bit_or<CRect>{});

    target_area.and_then([](const CRect &rect) -> std::optional<CRect> {
        setPointWindowPos(rect);
        return std::nullopt;
    });

    return 0;
}