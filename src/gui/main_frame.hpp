#pragma once
#include "../helper/stdafx.hpp"
#include <atlwinx.h>
#include "../helper/events.hpp"

template<typename T>
using BorderLessWindow = CWindowImpl<T, CWindow, CWinTraits<WS_POPUP>>;

class MainFrame : public BorderLessWindow<MainFrame> {
  private:
    static constexpr UINT_PTR TIMER_ID = 1;
    static constexpr UINT TICK_RATE = 20;

  public:
    MainFrame();
    LRESULT onCreate(LPCREATESTRUCT lpcs);
    void onDestroy();
    void onTimer(UINT_PTR uTimerID);
    void onShowWindow(BOOL show, int lParam);
    LRESULT onEraseBkgnd(HDC hdc);
    void moveToMousePos();
    LRESULT onSubmit(UINT uMsg,WPARAM wParam, LPARAM lParam);

    BEGIN_MSG_MAP_EX(MainFrame)

    MSG_WM_CREATE(onCreate)
    MSG_WM_DESTROY(onDestroy)
    MSG_WM_TIMER(onTimer)
    MSG_WM_SHOWWINDOW(onShowWindow)
    MSG_WM_ERASEBKGND(onEraseBkgnd)
    MESSAGE_HANDLER_EX(WM_SUBMIT, onSubmit)

    END_MSG_MAP()
};