#pragma once

#include <Windows.h>

struct UserState {
    HWND message_target;
    bool is_window_moving;
    bool is_altkey_pushing;
};
