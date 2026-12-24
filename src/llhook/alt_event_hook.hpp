#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"
#include "user_state.hpp"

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
