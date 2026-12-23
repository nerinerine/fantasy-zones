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
    bool is_ctrlkey_pushing;
};

void submitWindowEvent(UserState &user_state);

using UniqueHHOOK = std::unique_ptr<std::remove_pointer_t<HHOOK>,
                                    UniqueDeleter<::UnhookWindowsHookEx>>;
using UniqueHWINEVENTHOOK =
    std::unique_ptr<std::remove_pointer_t<HWINEVENTHOOK>,
                    UniqueDeleter<::UnhookWinEvent>>;

class AltEventHook;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
using AltEventHookBase = FfiClosureBase<AltEventHook, UserState, 3>;
class AltEventHook final : public AltEventHookBase {
  public:
    AltEventHook(std::shared_ptr<UserState> &user_state);
    AltEventHook(const AltEventHook &) = delete;
    AltEventHook(AltEventHook &&) noexcept;
    AltEventHook &operator=(const AltEventHook &) = delete;
    AltEventHook &operator=(AltEventHook &&) noexcept;
    ~AltEventHook() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();

  private:
    UniqueHHOOK m_hook;
};

class CtrlEventHook;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
using CtrlEventHookBase = FfiClosureBase<CtrlEventHook, UserState, 3>;
class CtrlEventHook final : public CtrlEventHookBase {
  public:
    CtrlEventHook(std::shared_ptr<UserState> &user_state);
    CtrlEventHook(const CtrlEventHook &) = delete;
    CtrlEventHook(CtrlEventHook &&) noexcept;
    CtrlEventHook &operator=(const CtrlEventHook &) = delete;
    CtrlEventHook &operator=(CtrlEventHook &&) noexcept;
    ~CtrlEventHook() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();

  private:
    UniqueHHOOK m_hook;
};

class MouseEventHook;
using MouseEventHookBase = FfiClosureBase<MouseEventHook, UserState, 3>;
class MouseEventHook : public MouseEventHookBase {
  public:
    MouseEventHook(std::shared_ptr<UserState> &user_state);
    MouseEventHook(const MouseEventHook &) = delete;
    MouseEventHook(MouseEventHook &&) noexcept;
    MouseEventHook &operator=(const MouseEventHook &) = delete;
    MouseEventHook &operator=(MouseEventHook &&) noexcept;
    ~MouseEventHook() = default;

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
