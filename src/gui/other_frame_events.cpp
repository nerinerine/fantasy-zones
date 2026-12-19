#include "main_frame.hpp"

#include "../desktop_info/atlinfo.hpp"
#include "../helper/resize.hpp"
#include "../res/resource.h"

constexpr std::wstring_view TIPS{
    L"fantacy zones is running!\nright click to stop"
};

LRESULT MainFrame::onCreate(LPCREATESTRUCT lpcs) {
    m_tray_icon.emplace(
        TrayIcon<1>{ m_hWnd,
                     LoadIconW(_Module.m_hInst, MAKEINTRESOURCEW(IDI_TRAYICON)),
                     TIPS });
    m_tray_icon->add();
    m_icon_guard.emplace(IconGuard{ &(m_tray_icon->data()) });
    SetMsgHandled(false);
    return 0;
}

void MainFrame::onDestroy() {
    m_tray_icon->remove();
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

void MainFrame::onShowWindow(BOOL show, int) {
    if (show) {
        SetTimer(TIMER_ID, TICK_RATE);
        moveToMousePos();
    } else {
        KillTimer(TIMER_ID);
    }
}

LRESULT MainFrame::onTrayIcon(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    const auto icon_msg = LOWORD(lParam);
    const auto iconid = HIWORD(lParam);

    if (icon_msg == WM_RBUTTONUP) {
        PostMessageW(WM_CLOSE);
    }

    return 0;
}