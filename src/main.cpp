#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <gsl/util>

#include "helper/stdafx.hpp"
#include <Psapi.h>

#include "gui/main_frame.hpp"
#include "llhook/alt_event_hook.hpp"
#include "llhook/ctrl_event_hook.hpp"
#include "llhook/mouse_event_hook.hpp"
#include "llhook/user_state.hpp"
#include "llhook/win_event_hook.hpp"

#include "helper/defer/import.hpp"
int WINAPI _tWinMain(HINSTANCE hInst,
                     HINSTANCE hInstPrev,
                     LPWSTR szCmdLine,
                     int nCmdShow) {
    // 使各种获取坐标的函数始终获取物理坐标
    // 这个函数的加入会让该程序不兼容win10以下的系统
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    //使用用户环境默认locale以使fmt可以正常打印宽字符串
    // std::setlocale(LC_ALL, "");

    auto logger = spdlog::basic_logger_mt("logger", "fantacy_zones.log");
    // 设置日志格式. 参数含义: [日期] [日志级别] [线程号] [数据]
    logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [%t] %v");
#ifdef DEBUG
    logger->set_level(spdlog::level::debug);
#else
    logger->set_level(spdlog::level::warn);
#endif
    spdlog::set_default_logger(logger);
    spdlog::info("test info");

    HRESULT hRes = ::CoInitialize(nullptr);
    ATLASSERT(SUCCEEDED(hRes));
    DEFER(::CoUninitialize);

    _Module.Init(nullptr, hInst);
    ATLASSERT(SUCCEEDED(hRes));
    DEFER([]() { _Module.Term(); });

    CMessageLoop loop{};
    _Module.AddMessageLoop(&loop);
    DEFER([]() { _Module.RemoveMessageLoop(); });

    MainFrame win{};
    if (win.Create(nullptr, nullptr, nullptr, 0, WS_EX_TOPMOST) == nullptr)
        [[unlikely]] {
        spdlog::error("window create failed!");
        return -1;
    }

    auto user_state = std::make_shared<UserState>(
        UserState{ .message_target = win.m_hWnd,
                   .is_window_moving = false,
                   .is_altkey_pushing = false});
    // 这里创建hook之后就可以放着不管了
    // loop.run的时候会自然的调用getMessage从而触发回调
    WinEventHook event_hook{ user_state };
    AltEventHook keyboard_hook{ user_state };
    MouseEventHook mouse_hook{ user_state };
    CtrlEventHook ctrl_hook{ user_state };

    // 跑分王什么的...忘了吧
    // EmptyWorkingSet(GetCurrentProcess());

    auto nRet = loop.Run();

    return nRet == 1;
}
#include "helper/defer/undef.hpp"
