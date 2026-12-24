#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"
#include "user_state.hpp"

class WinEventClosure final
    : public FfiClosureBase<WinEventClosure, UserState, 7> {
    using Base = FfiClosureBase<WinEventClosure, UserState, 7>;

  public:
    using Base::Base;
    using Base::getCode;

    WinEventClosure(const WinEventClosure &) = delete;
    WinEventClosure &operator=(const WinEventClosure &) = delete;
    WinEventClosure(WinEventClosure &&) noexcept = default;
    WinEventClosure &operator=(WinEventClosure &&) = delete;
    ~WinEventClosure() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();
};

struct WinEventHook {
    WinEventClosure closure;
    UniqueHWINEVENTHOOK hook;
};

[[nodiscard]] WinEventHook
createWinEventHook(std::shared_ptr<UserState> user_state);
