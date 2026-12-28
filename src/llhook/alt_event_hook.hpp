#pragma once

#include <array>
#include <memory>

#include "ffi_closure_base.hpp"
#include "hook_handle.hpp"
#include "user_state.hpp"

class AltClosure final : public FfiClosureBase<AltClosure, UserState> {
    using Base = FfiClosureBase<AltClosure, UserState>;

  public:
    static constexpr size_t ARG_SIZE = 3;
    using Base::Base;
    using Base::getCode;

    explicit AltClosure(std::shared_ptr<UserState> user_state);
    AltClosure(const AltClosure &) = delete;
    AltClosure &operator=(const AltClosure &) = delete;
    AltClosure(AltClosure &&) noexcept = default;
    AltClosure &operator=(AltClosure &&) = delete;
    ~AltClosure() = default;

    // FfiClosureBase used
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    static ffi_type *getReturnType();
    static FfiCallBack getCallBack();
};

struct AltEventHook {
    AltClosure closure;
    UniqueHHOOK hook;
};

[[nodiscard]] AltEventHook createAltEventHook(
    std::shared_ptr<UserState> user_state);
