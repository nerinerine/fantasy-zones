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
    auto &message_target = MouseClosure::parseUserData(user_data);

    // 取出入参
    std::span<void *> arg_ptr_view{ args, MouseClosure::ARG_SIZE };
    auto nCode = *static_cast<int *>(gsl::at(arg_ptr_view, 0));
    auto wParam = *static_cast<WPARAM *>(gsl::at(arg_ptr_view, 1));
    auto lParam = *static_cast<LPARAM *>(gsl::at(arg_ptr_view, 2));
    // 真正的逻辑部分
    if (nCode == HC_ACTION && wParam == WM_MOUSEWHEEL) [[unlikely]] {
        bool is_active = ::IsWindowVisible(message_target);
        if (is_active) [[unlikely]] {
            auto hook_info = std::bit_cast<MSLLHOOKSTRUCT *>(lParam);
            auto wheel_delta = std::bit_cast<short>(
                HIWORD(hook_info->mouseData));

            ::PostMessage(message_target,
                          (wheel_delta > 0 ? WM_PREV_PROFILE : WM_NEXT_PROFILE),
                          0,
                          0);
        }
    }

    *static_cast<LRESULT *>(
        ret) = CallNextHookEx(nullptr, nCode, wParam, lParam);
}
} // namespace

void installMouseEventHook(MouseEventHook &event_hook) {
    event_hook.hook.reset();

    UniqueHHOOK hook{
        SetWindowsHookExW(WH_MOUSE_LL, //hook 目标
                          // NOLINTNEXTLINE:libffi保证了这确实是安全的
                          reinterpret_cast<HOOKPROC>(
                              event_hook.closure.getCode()),
                          nullptr, //意义不明的参数
                          0        //0表示全局hook
                          ),
        {}
    };

    if (!hook) [[unlikely]] {
        spdlog::error("MouseEventHook set hook error: {}", GetLastError());
        return;
    }
    event_hook.hook = std::move(hook);
}

MouseEventHook createMouseEventHook(HWND message_target) {
    MouseClosure closure{ std::make_shared<HWND>(message_target) };
    MouseEventHook event_hook{ .closure = std::move(closure), .hook = {} };
    installMouseEventHook(event_hook);
    return event_hook;
}

MouseClosure::MouseClosure(std::shared_ptr<HWND> message_target)
    : MouseClosure::Base(std::move(message_target)) {
}

// FfiClosureBase used

std::array<ffi_type *, MouseClosure::ARG_SIZE> &MouseClosure::getArgTypes() {
    static std::array<ffi_type *, ARG_SIZE> val = { &ffi_type_sint,
                                                    &ffi_type_pointer,
                                                    &ffi_type_pointer };
    return val;
}

ffi_type *MouseClosure::getReturnType() {
    return &ffi_type_pointer;
}

FfiCallBack MouseClosure::getCallBack() {
    return MouseLLEventCallBack;
}
