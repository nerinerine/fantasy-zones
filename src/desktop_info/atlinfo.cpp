#include "atlinfo.hpp"
#include <fmt/format.h>
#include <spdlog/spdlog.h>

constexpr auto WINDOW_WIDTH_SCALE = 0.25;
constexpr auto WINDOW_HEIGHT_SCALE = 0.25;

[[nodiscard]] auto getMousePos() -> CPoint {
    CPoint pt;
    GetCursorPos(&pt);
    return pt;
}

auto getWorkArea() -> CRect {
    CRect work_area{};

    CPoint mousePos = getMousePos();
    HMONITOR monitor = MonitorFromPoint(mousePos, MONITOR_DEFAULTTONEAREST);
    // hyw
    MONITORINFO minfo = { .cbSize = sizeof(MONITORINFO) };
    if (GetMonitorInfoW(monitor, &minfo)) [[likely]] {
        work_area = minfo.rcWork;
    } else {
        spdlog::error("can't get monitor info");
    }
    return work_area;
}

auto getWindowSize(CSize screen_size) -> CSize {
    return CSize{ static_cast<int>(screen_size.cx * WINDOW_WIDTH_SCALE),
                  static_cast<int>(screen_size.cy * WINDOW_HEIGHT_SCALE) };
}