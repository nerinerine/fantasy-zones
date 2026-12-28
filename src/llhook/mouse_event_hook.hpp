#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"

class MouseClosure final : public FfiClosureBase<MouseClosure, HWND> {
    using Base = FfiClosureBase<MouseClosure, HWND>;

  public:
    static constexpr size_t ARG_SIZE = 3;
    using Base::Base;
    using Base::getCode;

    explicit MouseClosure(std::shared_ptr<HWND> message_target);
    MouseClosure(const MouseClosure &) = delete;
    MouseClosure &operator=(const MouseClosure &) = delete;
    MouseClosure(MouseClosure &&) noexcept = default;
    MouseClosure &operator=(MouseClosure &&) = delete;
    ~MouseClosure() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();
};

struct MouseEventHook {
    MouseClosure closure;
    UniqueHHOOK hook;
};

void installMouseEventHook(MouseEventHook &event_hook);
[[nodiscard]] MouseEventHook createMouseEventHook(HWND message_target);
