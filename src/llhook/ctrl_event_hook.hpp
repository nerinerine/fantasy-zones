#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"
#include "user_state.hpp"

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
