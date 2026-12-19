#pragma once

#include <array>
#include <memory>
#include <type_traits>
#include <atltypes.h>

#include "ffi_closure_base.hpp"
#include "../helper/unique_deleter.hpp"

struct UserState {
    HWND message_target;
    bool is_window_moving;
    bool is_altkey_pushing;
};

void submitWindowEvent(UserState &user_state);

using UniqueHHOOK = std::unique_ptr<std::remove_pointer_t<HHOOK>,
                                    UniqueDeleter<::UnhookWindowsHookEx>>;
using UniqueHWINEVENTHOOK =
    std::unique_ptr<std::remove_pointer_t<HWINEVENTHOOK>,
                    UniqueDeleter<::UnhookWinEvent>>;

class KeyboardHook;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
using KeyboardHookBase = FfiClosureBase<KeyboardHook, UserState, 3>;
class KeyboardHook final : public KeyboardHookBase {
  public:
    KeyboardHook(std::shared_ptr<UserState> &user_state);
    KeyboardHook(const KeyboardHook &) = delete;
    KeyboardHook(KeyboardHook &&) noexcept;
    KeyboardHook &operator=(const KeyboardHook &) = delete;
    KeyboardHook &operator=(KeyboardHook &&) noexcept;
    ~KeyboardHook() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();

  private:
    UniqueHHOOK m_hook;
};

class WinEventHook;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
using WinEventHookBase = FfiClosureBase<WinEventHook, UserState, 7>;
class WinEventHook final : public WinEventHookBase {
  public:
    WinEventHook(std::shared_ptr<UserState> &user_state);
    WinEventHook(const WinEventHook &) = delete;
    WinEventHook(WinEventHook &&) noexcept;
    WinEventHook &operator=(const WinEventHook &) = delete;
    WinEventHook &operator=(WinEventHook &&) noexcept;
    ~WinEventHook() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();

  private:
    UniqueHWINEVENTHOOK m_hook;
};