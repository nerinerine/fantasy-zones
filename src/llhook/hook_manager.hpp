#pragma once

#include <array>
#include <memory>
#include <atltypes.h>
#include <ffi.h>

struct UserState {
    HWND message_target;
    bool is_window_moving;
    bool is_altkey_pushing;
};

class KeyboardHook {
  public:
    KeyboardHook(std::shared_ptr<UserState> &user_state);
    KeyboardHook(KeyboardHook &) = delete;
    KeyboardHook(KeyboardHook &&);
    KeyboardHook &operator=(const KeyboardHook &) = delete;
    KeyboardHook &operator=(KeyboardHook &&);
    ~KeyboardHook();

  private:
    static std::array<ffi_type*, 3>& getArgTypes();
    std::unique_ptr<ffi_cif> m_cif;
    ffi_closure* m_closure;
    HHOOK m_hook;
    std::shared_ptr<UserState> m_user_state;
};