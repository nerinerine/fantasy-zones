#include "main_frame.hpp"

#include "../desktop_info/atlinfo.hpp"
#include "../helper/resize.hpp"

void MainFrame::switchToPrevProfile() {
    auto tmp_profile_paths_iter = (m_profile_paths_iter ==
                                           m_profile_paths.cbegin()
                                       ? std::prev(m_profile_paths.cend())
                                       : std::prev(m_profile_paths_iter));

    auto tmp_profile = loadProfile(*tmp_profile_paths_iter);
    if (!tmp_profile) [[unlikely]] {
        return;
    }
    m_profile_paths_iter = tmp_profile_paths_iter;
    m_profile = std::move(tmp_profile);
}

void MainFrame::switchToNextProfile() {
    auto tmp_profile_paths_iter = (m_profile_paths_iter ==
                                           std::prev(m_profile_paths.cend())
                                       ? m_profile_paths.cbegin()
                                       : std::next(m_profile_paths_iter));

    auto tmp_profile = loadProfile(*tmp_profile_paths_iter);
    if (!tmp_profile) [[unlikely]] {
        return;
    }
    m_profile_paths_iter = tmp_profile_paths_iter;
    m_profile = std::move(tmp_profile);
}

void MainFrame::moveToMousePos() {
    // 当前的屏幕矩形
    const auto work_area = getWorkArea();
    // 鼠标的绝对位置
    auto mouse_pos = getMousePos();
    // 鼠标在当前屏幕上的位置
    mouse_pos -= work_area.TopLeft();

    const auto rel_x = static_cast<double>(mouse_pos.x) / work_area.Width();
    const auto rel_y = static_cast<double>(mouse_pos.y) / work_area.Height();

    CRect winRect;
    resize(winRect, getWindowSize(work_area.Size()));

    // 期望的鼠标相对于窗口的位置
    const CSize mouse_pos_in_win{ static_cast<int>(rel_x * winRect.Width()),
                                  static_cast<int>(rel_y * winRect.Height()) };

    winRect.MoveToXY(mouse_pos - mouse_pos_in_win);

    SetWindowPos(nullptr, winRect, SWP_NOACTIVATE);
}

void MainFrame::multiSelectOn(std::set<size_t> &lhs, std::set<size_t> &&rhs) {
    lhs.insert_range(std::move(rhs));
}
void MainFrame::multiSelectOff(std::set<size_t> &lhs, std::set<size_t> &&rhs) {
    lhs = std::move(rhs);
}
