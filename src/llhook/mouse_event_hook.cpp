#include "mouse_event_hook.hpp"

#include <spdlog/spdlog.h>
#include <span>
#include <gsl/util>

#include "../gui/events.hpp"

// 贴一个HOOKPROC的定义作为参考
// typedef LRESULT (CALLBACK* HOOKPROC)(
// int code,
// WPARAM wParam,
// LPARAM lParam);

namespace {
// 给libffi用来动态生成代码的函数“模板”
void MouseLLEventCallBack(ffi_cif *cif,
                          void *ret,
                          void **args,
                          void *user_data) {
    // 取出user_state引用
    auto &user_state = *static_cast<UserState *>(user_data);

    // 取出入参
    std::span<void *> arg_ptr_view{ args, MouseEventHook::ARG_SIZE };
    auto nCode = *static_cast<int *>(gsl::at(arg_ptr_view, 0));
    auto wParam = *static_cast<WPARAM *>(gsl::at(arg_ptr_view, 1));
    auto lParam = *static_cast<LPARAM *>(gsl::at(arg_ptr_view, 2));
    // 真正的逻辑部分
    if (nCode == HC_ACTION && wParam == WM_MOUSEWHEEL) [[unlikely]] {
        bool is_active = ::IsWindowVisible(user_state.message_target);
        if (is_active) [[unlikely]] {
            auto hook_info = std::bit_cast<MSLLHOOKSTRUCT *>(lParam);
            auto wheel_delta = std::bit_cast<short>(
                HIWORD(hook_info->mouseData));

            ::PostMessage(user_state.message_target,
                          (wheel_delta > 0 ? WM_PREV_PROFILE : WM_NEXT_PROFILE),
                          0,
                          0);
        }
    }

    *static_cast<LRESULT *>(
        ret) = CallNextHookEx(nullptr, nCode, wParam, lParam);
}
} // namespace

MouseEventHook::MouseEventHook(std::shared_ptr<UserState> &user_state)
    : MouseEventHookBase(user_state),
      m_hook(SetWindowsHookExW(WH_MOUSE_LL, //hook 目标
                               // NOLINTNEXTLINE:libffi保证了这确实是安全的
                               reinterpret_cast<HOOKPROC>(getCode()), // 回调
                               nullptr, //意义不明的参数
                               0        //0表示全局hook
                               ),
             {}) {
    if (!m_hook) [[unlikely]] {
        spdlog::error("MouseEventHook set hook error: {}", GetLastError());
        return;
    }
}

MouseEventHook::MouseEventHook(MouseEventHook &&rhs) noexcept
    : MouseEventHookBase(std::move(rhs)), m_hook(std::move(rhs.m_hook)) {
}

MouseEventHook &MouseEventHook::operator=(MouseEventHook &&rhs) noexcept {
    if (this == &rhs) {
        return *this;
    }

    MouseEventHookBase::operator=(std::move(rhs));
    m_hook = std::move(rhs.m_hook);
    return *this;
}

// FfiClosureBase used

std::array<ffi_type *, MouseEventHook::ARG_SIZE> &MouseEventHook::
    getArgTypes() {
    static std::array<ffi_type *, ARG_SIZE> val = { &ffi_type_sint,
                                                    &ffi_type_pointer,
                                                    &ffi_type_pointer };
    return val;
}

ffi_type *MouseEventHook::getReturnType() {
    return &ffi_type_pointer;
}

FfiCallBack MouseEventHook::getCallBack() {
    return MouseLLEventCallBack;
}
