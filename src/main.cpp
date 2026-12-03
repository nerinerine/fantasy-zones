#include <clocale>

#include <fmt/format.h>
#include <gsl/util>

#include "helper/stdafx.hpp"
// NOLINTNEXTLINE:only micorsoft can do
CAppModule _Module;

#include "gui/main_frame.hpp"

#include "helper/defer/import.hpp"
int WINAPI _tWinMain(HINSTANCE hInst,
                     HINSTANCE hInstPrev,
                     LPWSTR szCmdLine,
                     int nCmdShow) {
    // int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow){
    std::setlocale(LC_ALL,
                   ""); //使用用户环境默认locale以使fmt可以正常打印宽字符串

    HRESULT hRes = ::CoInitialize(nullptr);
    ATLASSERT(SUCCEEDED(hRes));
    DEFER(::CoUninitialize);

    _Module.Init(nullptr, hInst);
    ATLASSERT(SUCCEEDED(hRes));
    DEFER([]() { _Module.Term(); });

    CMessageLoop loop{};
    _Module.AddMessageLoop(&loop);
    DEFER([]() { _Module.RemoveMessageLoop(); });

    MainFrame win;
    if (win.Create(nullptr) == nullptr) {
        ATLTRACE("window create failed!");
    }

    auto nRet = loop.Run();

    return nRet == 1;
}
#include "helper/defer/undef.hpp"
