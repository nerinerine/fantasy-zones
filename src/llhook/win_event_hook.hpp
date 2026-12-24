#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"
#include "user_state.hpp"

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
