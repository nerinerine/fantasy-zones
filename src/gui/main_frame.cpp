#include "main_frame.hpp"

#include "../desktop_info/info.hpp"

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
    // TODO: 将这里的几个自定义的rect/point修正为CRect
    const auto size = getScreenSize();
    const auto screenPos = getScreenStartPoint();
    const auto mousePos = getMousePos();
    // 鼠标在当前屏幕上的位置
    const Pos pos = { .x = mousePos.x - screenPos.x,
                      .y = mousePos.y - screenPos.y };
    const auto relPos = pos / size;
    CRect winRect;
    GetWindowRect(&winRect);
    winRect.MoveToXY(mousePos.x - static_cast<int>(winRect.Width() * relPos.x),
                     mousePos.y -
                         static_cast<int>(winRect.Height() * relPos.y));

    SetWindowPos(nullptr, winRect, SWP_NOACTIVATE);
}

LRESULT MainFrame::onEraseBkgnd(HDC hdc) {
    // TODO: 补全绘制逻辑
    return 0;
}

LRESULT MainFrame::onSubmit(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    // TODO: 补全移动逻辑
    return 0;
}