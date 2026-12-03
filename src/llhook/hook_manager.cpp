#include "hook_manager.hpp"

#include <fmt/format.h>
#include <span>
#include <gsl/util>
#include "../helper/events.hpp"

namespace {
void submitWindowEvent(UserState &user_state) {
    bool is_active = ::IsWindowVisible(user_state.message_target);
    if (user_state.is_window_moving && user_state.is_altkey_pushing)
        [[unlikely]] {
        // 满足激活条件，且处在暂停状态
        ::PostMessage(user_state.message_target, WM_SUBMIT, 0, 0);
        ::ShowWindow(user_state.message_target, SW_SHOWMINNOACTIVE);
    } else if (is_active && !user_state.is_window_moving) [[unlikely]] {
        // 处在激活状态时停止移动窗口
        ::PostMessage(user_state.message_target, WM_SUBMIT, 0, 0);
        ::ShowWindow(user_state.message_target, SW_HIDE);
    } else if (is_active && !user_state.is_altkey_pushing) [[unlikely]] {
        // 处在激活状态时松开alt
        ::ShowWindow(user_state.message_target, SW_HIDE);
    } //else 什么都不做
}

// 给libffi用来动态生成代码的两个函数“模板”
void keyboardLLEventCallBack(ffi_cif *cif,
                             void *ret,
                             void **args,
                             void *user_data) {
    // 取出user_state引用
    auto &user_state = *static_cast<UserState *>(user_data);

    // 取出入参
    std::span<void *> arg_ptr_view{ args, 3 };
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

using WinEventProc = void CALLBACK (*)(HWINEVENTHOOK hWinEventHook,
                                       DWORD event,
                                       HWND hwnd,
                                       LONG idObject,
                                       LONG idChild,
                                       DWORD idEventThread,
                                       DWORD dwmsEventTime);

std::array<ffi_type *, 3> &KeyboardHook::getArgTypes() {
    static std::array<ffi_type *, 3> val = { &ffi_type_sint,
                                             &ffi_type_pointer,
                                             &ffi_type_pointer };
    return val;
}

KeyboardHook::KeyboardHook(std::shared_ptr<UserState> &user_state)
    : m_cif(std::make_unique<ffi_cif>()),
      m_closure(),
      m_hook(),
      m_user_state(user_state) {
    auto stat = ffi_prep_cif(m_cif.get(),
                             FFI_DEFAULT_ABI,
                             getArgTypes().size(),
                             &ffi_type_pointer,
                             getArgTypes().data());
    if (stat != FFI_OK) {
        fmt::println("can't init ffi_cif:{}", static_cast<int>(stat));
        std::terminate();
    }

    void *code_ptr = nullptr;
    m_closure = static_cast<ffi_closure *>(
        ffi_closure_alloc(sizeof(ffi_closure), &code_ptr));
    if (!m_closure) {
        fmt::println("can't alloc closure");
        std::terminate();
    }

    stat = ffi_prep_closure_loc(m_closure,
                                m_cif.get(),
                                keyboardLLEventCallBack,
                                m_user_state.get(),
                                code_ptr);
    if (stat != FFI_OK) {
        fmt::println("can't config closure:{}", static_cast<int>(stat));
        std::terminate();
    }

    // NOLINTNEXTLINE:libffi保证了这确实是安全的
    auto callback_ptr = reinterpret_cast<HOOKPROC>(code_ptr);

    m_hook = SetWindowsHookEx(WH_KEYBOARD_LL, //hook 目标
                              callback_ptr,   // 回调
                              nullptr,        //意义不明的参数
                              0               //0表示全局hook
    );

    if (!m_hook) [[unlikely]] {
        fmt::println(stderr, "set hook error: {}", GetLastError());
        return;
    }
}

KeyboardHook::~KeyboardHook() {
    if (m_cif) {
        ffi_closure_free(m_closure);
    }
    if (m_hook) {
        UnhookWindowsHookEx(m_hook);
    }
}

KeyboardHook::KeyboardHook(KeyboardHook &&rhs)
    : m_cif(std::move(rhs.m_cif)),
      m_closure(rhs.m_closure),
      m_hook(rhs.m_hook),
      m_user_state(std::move(rhs.m_user_state)) {
    rhs.m_closure = nullptr;
    rhs.m_hook = nullptr;
}

KeyboardHook &KeyboardHook::operator=(KeyboardHook &&rhs) {
    if (this == &rhs) {
        return *this;
    }

    m_cif = std::move(rhs.m_cif);
    m_closure = rhs.m_closure;
    m_hook = rhs.m_hook;
    m_user_state = std::move(rhs.m_user_state);

    rhs.m_closure = nullptr;
    rhs.m_hook = nullptr;
    return *this;
}