#include "hook_manager.hpp"

#include <spdlog/spdlog.h>
#include <span>
#include <gsl/util>

// 贴一个HOOKPROC的定义作为参考
// typedef LRESULT (CALLBACK* HOOKPROC)(int code, WPARAM wParam, LPARAM lParam);

namespace {
// 给libffi用来动态生成代码的函数“模板”
void keyboardLLEventCallBack(ffi_cif *cif,
                             void *ret,
                             void **args,
                             void *user_data) {
    // 取出user_state引用
    auto &user_state = *static_cast<UserState *>(user_data);

    // 取出入参
    std::span<void *> arg_ptr_view{ args, KeyboardHook::ARG_SIZE };
    auto nCode = *static_cast<int *>(gsl::at(arg_ptr_view, 0));
    auto wParam = *static_cast<WPARAM *>(gsl::at(arg_ptr_view, 1));
    auto lParam = *static_cast<LPARAM *>(gsl::at(arg_ptr_view, 2));

    // 真正的逻辑部分
    if (nCode == HC_ACTION) [[unlikely]] {
        const auto pKeyBoard = std::bit_cast<KBDLLHOOKSTRUCT *>(lParam);
        if (pKeyBoard->vkCode == VK_LMENU) [[unlikely]] {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                user_state.is_altkey_pushing = true;
            }
            if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                user_state.is_altkey_pushing = false;
            }
            submitWindowEvent(user_state);
        }
    }

    *static_cast<LRESULT *>(
        ret) = CallNextHookEx(nullptr, nCode, wParam, lParam);
}
} // namespace

KeyboardHook::KeyboardHook(std::shared_ptr<UserState> &user_state)
    : KeyboardHookBase(user_state),
      m_hook(SetWindowsHookExW(WH_KEYBOARD_LL, //hook 目标
                               // NOLINTNEXTLINE:libffi保证了这确实是安全的
                               reinterpret_cast<HOOKPROC>(getCode()), // 回调
                               nullptr, //意义不明的参数
                               0        //0表示全局hook
                               )) {
    if (!m_hook) [[unlikely]] {
        spdlog::error("KeyboardHook set hook error: {}", GetLastError());
        return;
    }
}

KeyboardHook::~KeyboardHook() {
    if (m_hook) {
        UnhookWindowsHookEx(m_hook);
        m_hook = nullptr;
    }
}

KeyboardHook::KeyboardHook(KeyboardHook &&rhs)
    : KeyboardHookBase(std::move(rhs)), m_hook(rhs.m_hook) {
    rhs.m_hook = nullptr;
}

KeyboardHook &KeyboardHook::operator=(KeyboardHook &&rhs) {
    if (this == &rhs) {
        return *this;
    }

    KeyboardHookBase::operator=(std::move(rhs));

    if (m_hook) {
        UnhookWindowsHookEx(m_hook);
    }

    m_hook = rhs.m_hook;
    rhs.m_hook = nullptr;
    return *this;
}

// FfiClosureBase used

std::array<ffi_type *, KeyboardHook::ARG_SIZE> &KeyboardHook::getArgTypes() {
    static std::array<ffi_type *, ARG_SIZE> val = { &ffi_type_sint,
                                                    &ffi_type_pointer,
                                                    &ffi_type_pointer };
    return val;
}

ffi_type *KeyboardHook::getReturnType() {
    return &ffi_type_pointer;
}

FfiCallBack KeyboardHook::getCallBack() {
    return keyboardLLEventCallBack;
}