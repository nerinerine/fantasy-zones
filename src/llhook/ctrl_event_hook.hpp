#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"

class CtrlClosure final : public FfiClosureBase<CtrlClosure, HWND> {
    using Base = FfiClosureBase<CtrlClosure, HWND>;

  public:
    static constexpr size_t ARG_SIZE = 3;
    using Base::Base;
    using Base::getCode;
    using Base::parseUserData;

    explicit CtrlClosure(std::shared_ptr<HWND> message_target);
    CtrlClosure(const CtrlClosure &) = delete;
    CtrlClosure &operator=(const CtrlClosure &) = delete;
    CtrlClosure(CtrlClosure &&) noexcept = default;
    CtrlClosure &operator=(CtrlClosure &&) = delete;
    ~CtrlClosure() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();
};

struct CtrlEventHook {
    CtrlClosure closure;
    UniqueHHOOK hook;
};

void installCtrlEventHook(CtrlEventHook &event_hook);
[[nodiscard]] CtrlEventHook createCtrlEventHook(HWND message_target);
