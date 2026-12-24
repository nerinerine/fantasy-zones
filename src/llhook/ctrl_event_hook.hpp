#pragma once

#include <array>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"

class CtrlEventHook;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
using CtrlEventHookBase = FfiClosureBase<CtrlEventHook, HWND, 3>;
class CtrlEventHook final : public CtrlEventHookBase {
  public:
    CtrlEventHook(HWND &message_target);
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
