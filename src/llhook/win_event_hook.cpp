#include "hook_manager.hpp"

#include <fmt/format.h>
#include <span>
#include <gsl/util>
#include <spdlog/spdlog.h>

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

std::array<ffi_type *, WinEventHook::ARG_SIZE> &WinEventHook::getArgTypes() {
    static std::array<ffi_type *, ARG_SIZE> val = {
        &ffi_type_pointer, &ffi_type_ulong, &ffi_type_pointer, &ffi_type_slong,
        &ffi_type_slong,   &ffi_type_ulong, &ffi_type_ulong
    };

    return val;
}

WinEventHook::WinEventHook(std::shared_ptr<UserState> &user_state)
    : m_cif(std::make_unique<ffi_cif>()),
      m_closure(),
      m_hook(),
      m_user_state(user_state) {
    auto stat = ffi_prep_cif(m_cif.get(),
                             FFI_DEFAULT_ABI,
                             getArgTypes().size(),
                             &ffi_type_void,
                             getArgTypes().data());
    if (stat != FFI_OK) [[unlikely]] {
        spdlog::error("WinEventHook can't init ffi_cif:{}",
                      static_cast<int>(stat));
        std::terminate();
    }

    void *code_ptr = nullptr;
    m_closure = static_cast<ffi_closure *>(
        ffi_closure_alloc(sizeof(ffi_closure), &code_ptr));
    if (!m_closure) [[unlikely]] {
        spdlog::error("WinEventHook can't alloc closure");
        std::terminate();
    }

    stat = ffi_prep_closure_loc(
        m_closure, m_cif.get(), winEventCallBack, m_user_state.get(), code_ptr);
    if (stat != FFI_OK) [[unlikely]] {
        spdlog::error("WinEventHook can't config closure:{}",
                      static_cast<int>(stat));
        std::terminate();
    }

    // NOLINTNEXTLINE:libffi保证了这确实是安全的
    auto callback_ptr = reinterpret_cast<WINEVENTPROC>(code_ptr);

    m_hook = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART,
                             EVENT_SYSTEM_MOVESIZEEND,
                             nullptr,
                             callback_ptr,
                             0,
                             0,
                             WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

    if (!m_hook) [[unlikely]] {
        spdlog::error("WinEventHook set hook error: {}", GetLastError());
        return;
    }
}

WinEventHook::~WinEventHook() {
    if (m_closure) {
        ffi_closure_free(m_closure);
    }
    if (m_hook) {
        UnhookWinEvent(m_hook);
    }
}

WinEventHook::WinEventHook(WinEventHook &&rhs)
    : m_cif(std::move(rhs.m_cif)),
      m_closure(rhs.m_closure),
      m_hook(rhs.m_hook),
      m_user_state(std::move(rhs.m_user_state)) {
    rhs.m_closure = nullptr;
    rhs.m_hook = nullptr;
}

WinEventHook &WinEventHook::operator=(WinEventHook &&rhs) {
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