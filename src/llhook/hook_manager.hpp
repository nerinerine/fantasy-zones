#pragma once

#include <array>
#include <memory>
#include <atltypes.h>
#include <ffi.h>

// 使用libffi创建closure的方式解决了callback不能附加user_data的问题
// 除了入参类型转换的部分可能存在问题，其他的部分都用比较优雅的方式解决了
// 虽然知道微软不给llhook的callback附加user_data是有性能或者其他各种各样的考虑
// （可能也有点历史问题在里面）
// 但这并不妨碍我们软8分钱不是吗（

struct UserState {
    HWND message_target;
    bool is_window_moving;
    bool is_altkey_pushing;
};

void submitWindowEvent(UserState &user_state);

class KeyboardHook final {
  public:
    KeyboardHook(std::shared_ptr<UserState> &user_state);
    KeyboardHook(const KeyboardHook &) = delete;
    KeyboardHook(KeyboardHook &&);
    KeyboardHook &operator=(const KeyboardHook &) = delete;
    KeyboardHook &operator=(KeyboardHook &&);
    ~KeyboardHook();
    static constexpr size_t ARG_SIZE = 3;

  private:
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    std::unique_ptr<ffi_cif> m_cif;
    ffi_closure *m_closure;
    HHOOK m_hook;
    std::shared_ptr<UserState> m_user_state;
};

class WinEventHook final {
  public:
    WinEventHook(std::shared_ptr<UserState> &user_state);
    WinEventHook(const WinEventHook &) = delete;
    WinEventHook(WinEventHook &&);
    WinEventHook &operator=(const WinEventHook &) = delete;
    WinEventHook &operator=(WinEventHook &&);
    ~WinEventHook();
    static constexpr size_t ARG_SIZE = 7;

  private:
    static std::array<ffi_type *, ARG_SIZE> &getArgTypes();
    std::unique_ptr<ffi_cif> m_cif;
    ffi_closure *m_closure;
    HWINEVENTHOOK m_hook;
    std::shared_ptr<UserState> m_user_state;
};