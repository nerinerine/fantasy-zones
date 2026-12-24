#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"
#include "user_state.hpp"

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
