#include <clocale>

#include <fmt/format.h>
#include <gsl/util>

#include "helper/stdafx.hpp"
#include <Psapi.h>

#include "gui/main_frame.hpp"
#include "llhook/hook_manager.hpp"
#include "config/config.hpp"

#include "helper/defer/import.hpp"
int WINAPI _tWinMain(HINSTANCE hInst,
                     HINSTANCE hInstPrev,
                     LPWSTR szCmdLine,
                     int nCmdShow) {
    // 使各种获取坐标的函数始终获取物理坐标
    // 这个函数的加入会让该程序不兼容win10以下的系统
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    //使用用户环境默认locale以使fmt可以正常打印宽字符串
    std::setlocale(LC_ALL, "");

    auto conf = loadConfig(L"./setting.json");
    if (!conf) [[unlikely]] {
        fmt::println(stderr, "can't find settings");
        return -1;
    }

    HRESULT hRes = ::CoInitialize(nullptr);
    ATLASSERT(SUCCEEDED(hRes));
    DEFER(::CoUninitialize);

    _Module.Init(nullptr, hInst);
    ATLASSERT(SUCCEEDED(hRes));
    DEFER([]() { _Module.Term(); });

    CMessageLoop loop{};
    _Module.AddMessageLoop(&loop);
    DEFER([]() { _Module.RemoveMessageLoop(); });

    MainFrame win{ std::move(conf) };
    if (win.Create(nullptr, nullptr, nullptr, 0, WS_EX_TOPMOST) == nullptr)
        [[unlikely]] {
        fmt::println(stderr, "window create failed!");
        return -1;
    }

    auto user_state = std::make_shared<UserState>(
        UserState{ .message_target = win.m_hWnd,
                   .is_window_moving = false,
                   .is_altkey_pushing = false });
    // 这里创建hook之后就可以放着不管了
    // loop.run的时候会自然的调用getMessage从而触发回调
    WinEventHook event_hook{ user_state };
    KeyboardHook keyboard_hook{ user_state };

    EmptyWorkingSet(GetCurrentProcess());

    auto nRet = loop.Run();

    return nRet == 1;
}
#include "helper/defer/undef.hpp"
