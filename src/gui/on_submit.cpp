#include "main_frame.hpp"

#include "../helper/set_point_window_pos.hpp"

LRESULT MainFrame::onSubmit(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    m_target_area.and_then([](const CRect&rect)->std::optional<CRect>{
        setPointWindowPos(rect);
        return std::nullopt;
    });
    return 0;
}