#include "set_point_window_pos.hpp"

#include <ranges>

#include <fmt/format.h>
#include "../desktop_info/atlinfo.hpp"

#include <windows.h>
#include <dwmapi.h>

using std::ranges::views::iota;

// 应当在sdl window隐藏后使用！！！
void setPointWindowPos(const GridItem *grid) {
    auto point_window = WindowFromPoint(getMousePos());
    if (!point_window) [[unlikely]] {
        fmt::println(stderr, "error:no point window");
        return;
    }
    LONG_PTR style = GetWindowLongPtr(point_window, GWL_STYLE);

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

    const auto offset = (shadow_rect.Size() - window_rect.Size()) / 2;
    const auto work_area = getWorkArea();

    auto to_rect = grid->outerRect(work_area);
    to_rect.DeflateRect(offset);
    to_rect.MoveToXY(shadow_rect.TopLeft()); //重设原点以防出现阴影不对称的问题

    SetWindowPos(point_window,
                 nullptr,
                 to_rect.left,
                 to_rect.top,
                 to_rect.Width(),
                 to_rect.Height(),
                 0);
}