#include "submit_window_event.hpp"
#include "../gui/events.hpp"

void submitWindowEvent(UserState &user_state) {
    bool is_active = ::IsWindowVisible(user_state.message_target);
    if (user_state.is_window_moving && user_state.is_altkey_pushing)
        [[unlikely]] {
        // 满足激活条件，且处在暂停状态
        // ::PostMessage(user_state.message_target, WM_SUBMIT, 0, 0);
        ::ShowWindow(user_state.message_target, SW_SHOWNOACTIVATE);
    } else if (is_active && !user_state.is_window_moving) [[unlikely]] {
        // 处在激活状态时停止移动窗口
        ::PostMessage(user_state.message_target, WM_SUBMIT, 0, 0);
        ::ShowWindow(user_state.message_target, SW_HIDE);
    } else if (is_active && !user_state.is_altkey_pushing) [[unlikely]] {
        // 处在激活状态时松开alt
        ::ShowWindow(user_state.message_target, SW_HIDE);
    } //else 什么都不做
}