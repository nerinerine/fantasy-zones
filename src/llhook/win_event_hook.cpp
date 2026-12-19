#include "hook_manager.hpp"

#include <spdlog/spdlog.h>
#include <span>
#include <gsl/util>

// 贴一个WINEVENTPROC的定义作为参考
// typedef VOID (CALLBACK* WINEVENTPROC)(
// HWINEVENTHOOK hWinEventHook,
// DWORD         event,
// HWND          hwnd,
// LONG          idObject,
// LONG          idChild,
// DWORD         idEventThread,
// DWORD         dwmsEventTime);

namespace {
// 给libffi用来动态生成代码的函数“模板”
void winEventCallBack(ffi_cif *cif, void *ret, void **args, void *user_data) {
    // 取出user_state引用
    auto &user_state = *static_cast<UserState *>(user_data);

    std::span<void *> arg_ptr_view{ args, WinEventHook::ARG_SIZE };
    auto event = *static_cast<DWORD *>(gsl::at(arg_ptr_view, 1));

    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        user_state.is_window_moving = true;
    } else if (event == EVENT_SYSTEM_MOVESIZEEND) {
        user_state.is_window_moving = false;
    }

    submitWindowEvent(user_state);
}
} // namespace

WinEventHook::WinEventHook(std::shared_ptr<UserState> &user_state)
    : WinEventHookBase(user_state),
      m_hook(SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART,
                             EVENT_SYSTEM_MOVESIZEEND,
                             nullptr,
                             // NOLINTNEXTLINE:libffi保证了这确实是安全的
                             reinterpret_cast<WINEVENTPROC>(getCode()),
                             0,
                             0,
                             WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS)) {
    if (!m_hook) [[unlikely]] {
        spdlog::error("WinEventHook set hook error: {}", GetLastError());
        return;
    }
}

WinEventHook::~WinEventHook() {
    if (m_hook) {
        UnhookWinEvent(m_hook);
    }
}

WinEventHook::WinEventHook(WinEventHook &&rhs)
    : WinEventHookBase(std::move(rhs)), m_hook(rhs.m_hook) {
    rhs.m_hook = nullptr;
}

WinEventHook &WinEventHook::operator=(WinEventHook &&rhs) {
    if (this == &rhs) {
        return *this;
    }

    WinEventHookBase::operator=(std::move(rhs));

    if (m_hook) {
        UnhookWinEvent(m_hook);
    }

    m_hook = rhs.m_hook;
    rhs.m_hook = nullptr;
    return *this;
}

// FfiClosureBase used

std::array<ffi_type *, WinEventHook::ARG_SIZE> &WinEventHook::getArgTypes() {
    static std::array<ffi_type *, ARG_SIZE> val = {
        &ffi_type_pointer, &ffi_type_ulong, &ffi_type_pointer, &ffi_type_slong,
        &ffi_type_slong,   &ffi_type_ulong, &ffi_type_ulong
    };

    return val;
}

ffi_type *WinEventHook::getReturnType() {
    return &ffi_type_void;
}

FfiCallBack WinEventHook::getCallBack() {
    return winEventCallBack;
}