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
    auto &message_target = CtrlClosure::parseUserData(user_data);

    // 取出入参
    std::span<void *> arg_ptr_view{ args, CtrlClosure::ARG_SIZE };
    auto nCode = *static_cast<int *>(gsl::at(arg_ptr_view, 0));
    auto wParam = *static_cast<WPARAM *>(gsl::at(arg_ptr_view, 1));
    auto lParam = *static_cast<LPARAM *>(gsl::at(arg_ptr_view, 2));

    if (nCode == HC_ACTION) {
        const auto pKeyBoard = std::bit_cast<KBDLLHOOKSTRUCT *>(lParam);
        if (pKeyBoard->vkCode == VK_LCONTROL) [[unlikely]] {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                ::PostMessage(message_target, WM_MULTISELECT_ON, 0, 0);
            } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP)
                [[unlikely]] {
                ::PostMessage(message_target, WM_MULTISELECT_OFF, 0, 0);
            }
        }
    }

    *static_cast<LRESULT *>(
        ret) = CallNextHookEx(nullptr, nCode, wParam, lParam);
}
} // namespace

void installCtrlEventHook(CtrlEventHook &event_hook) {
    event_hook.hook.reset();

    UniqueHHOOK hook{
        SetWindowsHookExW(WH_KEYBOARD_LL, //hook 目标
                          // NOLINTNEXTLINE:libffi保证了这确实是安全的
                          reinterpret_cast<HOOKPROC>(
                              event_hook.closure.getCode()),
                          nullptr, //意义不明的参数
                          0        //0表示全局hook
                          ),
        {}
    };

    if (!hook) [[unlikely]] {
        spdlog::error("CtrlEventHook set hook error: {}", GetLastError());
        return;
    }
    event_hook.hook = std::move(hook);
}

CtrlEventHook createCtrlEventHook(HWND message_target) {
    CtrlClosure closure{ std::make_shared<HWND>(message_target) };
    CtrlEventHook event_hook{ .closure = std::move(closure), .hook = {} };
    installCtrlEventHook(event_hook);
    return event_hook;
}

CtrlClosure::CtrlClosure(std::shared_ptr<HWND> message_target)
    : CtrlClosure::Base(std::move(message_target)) {
}

// FfiClosureBase used

std::array<ffi_type *, CtrlClosure::ARG_SIZE> &CtrlClosure::getArgTypes() {
    static std::array<ffi_type *, ARG_SIZE> val = { &ffi_type_sint,
                                                    &ffi_type_pointer,
                                                    &ffi_type_pointer };
    return val;
}

ffi_type *CtrlClosure::getReturnType() {
    return &ffi_type_pointer;
}

FfiCallBack CtrlClosure::getCallBack() {
    return ctrlLLEventCallBack;
}
