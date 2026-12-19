#pragma once

#include <array>
#include <memory>
#include <atltypes.h>
#include "ffi_closure_base.hpp"

struct UserState {
    HWND message_target;
    bool is_window_moving;
    bool is_altkey_pushing;
};

void submitWindowEvent(UserState &user_state);

class KeyboardHook;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
using KeyboardHookBase = FfiClosureBase<KeyboardHook, UserState, 3>;
class KeyboardHook final : public KeyboardHookBase {
  public:
    KeyboardHook(std::shared_ptr<UserState> &user_state);
    KeyboardHook(const KeyboardHook &) = delete;
    KeyboardHook(KeyboardHook &&);
    KeyboardHook &operator=(const KeyboardHook &) = delete;
    KeyboardHook &operator=(KeyboardHook &&);
    ~KeyboardHook();

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();

  private:
    HHOOK m_hook;
};

class WinEventHook;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
using WinEventHookBase = FfiClosureBase<WinEventHook, UserState, 7>;
class WinEventHook final : public WinEventHookBase {
  public:
    WinEventHook(std::shared_ptr<UserState> &user_state);
    WinEventHook(const WinEventHook &) = delete;
    WinEventHook(WinEventHook &&);
    WinEventHook &operator=(const WinEventHook &) = delete;
    WinEventHook &operator=(WinEventHook &&);
    ~WinEventHook();

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();

  private:
    HWINEVENTHOOK m_hook;
};