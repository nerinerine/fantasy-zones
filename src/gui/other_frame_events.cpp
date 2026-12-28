#include "main_frame.hpp"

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
    m_ctrl_hook.emplace(CtrlEventHook{
        .closure = CtrlClosure{ std::make_shared<HWND>(m_hWnd) }, .hook = {} });
    m_mouse_hook.emplace(MouseEventHook{
        .closure = MouseClosure{ std::make_shared<HWND>(m_hWnd) },
        .hook = {} });

    if (!m_ctrl_hook || !m_mouse_hook) {
        spdlog::error("can't create ctrl/mouse hooks");
        std::terminate();
    }

    SetMsgHandled(false);
    return 0;
}

void MainFrame::onDestroy() {
    if (m_tray_icon) {
        m_tray_icon->remove();
    }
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
    // NOLINTBEGIN (bugprone-unchecked-optional-access) already checked in function onCreate
    if (show) {
        m_selected_grids = {};
        m_selected_grids_operator = multiSelectOff;
        SetTimer(TIMER_ID, TICK_RATE);
        installCtrlEventHook(*m_ctrl_hook);
        installMouseEventHook(*m_mouse_hook);
        moveToMousePos();
    } else {
        KillTimer(TIMER_ID);
        m_ctrl_hook->hook.reset();
        m_mouse_hook->hook.reset();
    }
    // NOLINTEND
}

LRESULT MainFrame::onTrayIcon(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    const auto icon_msg = LOWORD(lParam);
    const auto iconid = HIWORD(lParam);

    if (icon_msg == WM_RBUTTONUP) {
        PostMessageW(WM_CLOSE);
    }

    return 0;
}