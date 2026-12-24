#pragma once
#include <set>
#include <optional>
#include "../helper/stdafx.hpp"
#include <atlwinx.h>
#include <atltheme.h>
#include "events.hpp"
#include "../profile/profile.hpp"
#include "../grid/hilight_rect.hpp"
#include "../tray/tray_icon.hpp"
#include "../tray/icon_guard.hpp"
#include "../llhook/ctrl_event_hook.hpp"
#include "../llhook/mouse_event_hook.hpp"

template <typename T>
using BorderLessWindow = CWindowImpl<T, CWindow, CWinTraits<WS_POPUP>>;

class MainFrame final : public BorderLessWindow<MainFrame>,
                        public CBufferedPaintImpl<MainFrame> {
  public:
    static constexpr UINT_PTR TIMER_ID = 1;
    static constexpr UINT TICK_RATE = 20;

    MainFrame();
    MainFrame(const MainFrame &rhs) = delete;
    MainFrame(MainFrame &&rhs) = delete;
    MainFrame &operator=(const MainFrame &rhs) = delete;
    MainFrame &operator=(MainFrame &&rhs) = delete;
    ~MainFrame() override = default;

    LRESULT onCreate(LPCREATESTRUCT lpcs);
    void onDestroy();
    void onTimer(UINT_PTR uTimerID);
    void onShowWindow(BOOL show, int lParam);
    LRESULT onSubmit(UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT onTrayIcon(UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT onMultiSelect(UINT uMsg, WPARAM wParam, LPARAM lParam);
    // callback for CBufferedPaintImpl
    void DoPaint(HDC wParam, RECT rect);

    // callback to set state

    // NOLINTBEGIN

    // 关掉-Wunused-value，没办法，这依托
    // 未使用值的表达式恰恰是为了解决老版本msvc的报警告问题
    // 同时关掉-Winconsistent-missing-override，依旧陈年老代码缺胳膊少腿
    // 呜，苦呀西~
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-value"
#pragma clang diagnostic ignored "-Winconsistent-missing-override"
#endif

    BEGIN_MSG_MAP_EX(MainFrame)

    MSG_WM_CREATE(onCreate)
    MSG_WM_DESTROY(onDestroy)
    MSG_WM_TIMER(onTimer)
    MSG_WM_SHOWWINDOW(onShowWindow)

    MESSAGE_HANDLER_EX(WM_SUBMIT, onSubmit)
    MESSAGE_HANDLER_EX(WM_PREV_PROFILE,
                       [this](UINT uMsg, WPARAM wParam, LPARAM lParam) {
                           m_selected_grids = {};
                           switchToPrevProfile();
                           return 0;
                       })
    MESSAGE_HANDLER_EX(WM_NEXT_PROFILE,
                       [this](UINT uMsg, WPARAM wParam, LPARAM lParam) {
                           m_selected_grids = {};
                           switchToNextProfile();
                           return 0;
                       })
    MESSAGE_HANDLER_EX(WM_MULTISELECT_ON,
                       [this](UINT uMsg, WPARAM wParam, LPARAM lParam) {
                           m_selected_grids_operator = multiSelectOn;
                           return 0;
                       })
    MESSAGE_HANDLER_EX(WM_MULTISELECT_OFF,
                       [this](UINT uMsg, WPARAM wParam, LPARAM lParam) {
                           m_selected_grids_operator = multiSelectOff;
                           return 0;
                       })
    MESSAGE_HANDLER_EX(WM_TRAYICON, onTrayIcon)
    CHAIN_MSG_MAP(CBufferedPaintImpl<MainFrame>)
    if (m_icon_guard) [[likely]] {
        CHAIN_MSG_MAP_MEMBER((*m_icon_guard))
    }

    END_MSG_MAP()

#ifdef __clang__
#pragma clang diagnostic pop
#endif

    // NOLINTEND

  private:
    void moveToMousePos();
    void switchToPrevProfile();
    void switchToNextProfile();
    static void multiSelectOn(std::set<size_t> &, std::set<size_t> &&);
    static void multiSelectOff(std::set<size_t> &, std::set<size_t> &&);
    HilightRect m_hilight;

    std::optional<TrayIcon<1>> m_tray_icon;
    std::optional<IconGuard> m_icon_guard;

    ProfileHandle m_profile;
    std::vector<std::wstring> m_profile_paths;
    std::vector<std::wstring>::const_iterator m_profile_paths_iter;

    std::set<size_t> m_selected_grids;
    using GridsOp = void (*)(std::set<size_t> &, std::set<size_t> &&);
    GridsOp m_selected_grids_operator{ multiSelectOff };

    std::optional<CtrlEventHook> m_ctrl_hook;
    std::optional<MouseEventHook> m_mouse_hook;
};
