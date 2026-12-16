#include "set_point_window_pos.hpp"

#include <ranges>

#include <fmt/format.h>
#include <spdlog/spdlog.h>

#include "../desktop_info/atlinfo.hpp"

#include <windows.h>
#include <dwmapi.h>

using std::ranges::views::iota;

// 应当在sdl window隐藏后使用！！！
void setPointWindowPos(const CRect rect) {
    auto point_window = WindowFromPoint(getMousePos());
    if (!point_window) [[unlikely]] {
        spdlog::warn("error:no point window");
        return;
    }
    LONG_PTR style = GetWindowLongPtrW(point_window, GWL_STYLE);

    for (const auto i : iota(0, 128)) {
        if ((style & WS_THICKFRAME)) {
            break;
        }
        point_window = GetParent(point_window);
        style = GetWindowLongPtr(point_window, GWL_STYLE);
    }

    if (!(style & WS_THICKFRAME)) [[unlikely]] {
        // 要是一直找不到有边框的窗口那就摆烂了...
        return;
    }

    CRect window_rect{}; //窗口的大小
    CRect shadow_rect{}; //算上阴影之后窗口的真实大小
    GetWindowRect(point_window, &window_rect);
    DwmGetWindowAttribute(point_window,
                          DWMWA_EXTENDED_FRAME_BOUNDS,
                          &shadow_rect,
                          sizeof(CRect));

    auto offset = (shadow_rect.Size() - window_rect.Size());

    offset = { offset.cx / 2, offset.cy / 2 };

    auto to_rect = rect;
    to_rect.DeflateRect(offset.cx, offset.cy);

    SetWindowPos(point_window,
                 nullptr,
                 to_rect.left,
                 to_rect.top,
                 to_rect.Width(),
                 to_rect.Height(),
                 0);
}