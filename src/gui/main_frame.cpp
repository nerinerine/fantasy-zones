#include "main_frame.hpp"

#include "../desktop_info/atlinfo.hpp"

MainFrame::MainFrame() : m_bMsgHandled() {
}

LRESULT MainFrame::onCreate(LPCREATESTRUCT lpcs) {
    SetTimer(TIMER_ID, TICK_RATE);

    SetMsgHandled(false);
    return 0;
}

void MainFrame::onDestroy() {
    KillTimer(TIMER_ID);
    PostQuitMessage(0);
    SetMsgHandled(false);
}

void MainFrame::onTimer(UINT_PTR uTimerID) {
    if (TIMER_ID != uTimerID) {
        SetMsgHandled(false);
        return;
    }

    RedrawWindow();
}

void MainFrame::onShowWindow(BOOL show, int) {
    if (show) {
        moveToMousePos();
    }
}

void MainFrame::moveToMousePos() {
    // TODO: 缩放窗口适应新的屏幕分辨率
    const auto work_area = getWorkArea();
    auto mouse_pos = getMousePos();
    // 鼠标在当前屏幕上的位置
    mouse_pos -= work_area.TopLeft();

    const auto rel_x = static_cast<double>(mouse_pos.x) / work_area.Width();
    const auto rel_y = static_cast<double>(mouse_pos.y) / work_area.Height();

    CRect winRect;
    GetWindowRect(&winRect);

    // 期望的鼠标相对于窗口的位置
    const CSize mouse_pos_in_win{ static_cast<int>(rel_x * winRect.Width()),
                                  static_cast<int>(rel_y * winRect.Height()) };

    winRect.MoveToXY(mouse_pos - mouse_pos_in_win);

    SetWindowPos(nullptr, winRect, SWP_NOACTIVATE);
}

LRESULT MainFrame::onPaint(HDC hdc) {
    // TODO: 补全绘制逻辑
    return 0;
}

LRESULT MainFrame::onSubmit(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    // TODO: 补全移动逻辑
    return 0;
}