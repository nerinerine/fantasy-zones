#include "ctrl_event_hook.hpp"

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
void ctrlLLEventCallBack(ffi_cif *cif,
                         void *ret,
                         void **args,
                         void *user_data) {
    // 取出user_state引用
    auto &user_state = *static_cast<UserState *>(user_data);

    // 取出入参
    std::span<void *> arg_ptr_view{ args, CtrlEventHook::ARG_SIZE };
    auto nCode = *static_cast<int *>(gsl::at(arg_ptr_view, 0));
    auto wParam = *static_cast<WPARAM *>(gsl::at(arg_ptr_view, 1));
    auto lParam = *static_cast<LPARAM *>(gsl::at(arg_ptr_view, 2));

    if (nCode == HC_ACTION) {
        const auto pKeyBoard = std::bit_cast<KBDLLHOOKSTRUCT *>(lParam);
        if (pKeyBoard->vkCode == VK_LCONTROL) [[unlikely]] {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                ::PostMessage(user_state.message_target,
                              WM_MULTISELECT_ON,
                              0,
                              0);
            } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP)
                [[unlikely]] {
                ::PostMessage(user_state.message_target,
                              WM_MULTISELECT_OFF,
                              0,
                              0);
            }
        }
    }

    *static_cast<LRESULT *>(
        ret) = CallNextHookEx(nullptr, nCode, wParam, lParam);
}
} // namespace

CtrlEventHook::CtrlEventHook(std::shared_ptr<UserState> &user_state)
    : CtrlEventHookBase(user_state),
      m_hook(SetWindowsHookExW(WH_KEYBOARD_LL, //hook 目标
                               // NOLINTNEXTLINE:libffi保证了这确实是安全的
                               reinterpret_cast<HOOKPROC>(getCode()), // 回调
                               nullptr, //意义不明的参数
                               0        //0表示全局hook
                               ),
             {}) {
    if (!m_hook) [[unlikely]] {
        spdlog::error("CtrlEventHook set hook error: {}", GetLastError());
        return;
    }
}

CtrlEventHook::CtrlEventHook(CtrlEventHook &&rhs) noexcept
    : CtrlEventHookBase(std::move(rhs)), m_hook(std::move(rhs.m_hook)) {
}

CtrlEventHook &CtrlEventHook::operator=(CtrlEventHook &&rhs) noexcept {
    if (this == &rhs) {
        return *this;
    }

    CtrlEventHookBase::operator=(std::move(rhs));
    m_hook = std::move(rhs.m_hook);
    return *this;
}

// FfiClosureBase used

std::array<ffi_type *, CtrlEventHook::ARG_SIZE> &CtrlEventHook::getArgTypes() {
    static std::array<ffi_type *, ARG_SIZE> val = { &ffi_type_sint,
                                                    &ffi_type_pointer,
                                                    &ffi_type_pointer };
    return val;
}

ffi_type *CtrlEventHook::getReturnType() {
    return &ffi_type_pointer;
}

FfiCallBack CtrlEventHook::getCallBack() {
    return ctrlLLEventCallBack;
}
