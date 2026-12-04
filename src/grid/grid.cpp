#include "grid.hpp"

[[nodiscard]] auto GridItem::innerRect(const CRect &calc_area) const -> CRect {
    CRect ret = outerRect(calc_area);
    ret.InflateRect(-BORDER, -BORDER);
    if (ret.Width() < 0) {
        ret.right = ret.left;
    }
    if (ret.Height() < 0) {
        ret.bottom = ret.top;
    }
    return ret;
}

[[nodiscard]] auto GridItem::outerRect(const CRect &calc_area) const -> CRect {
    return { static_cast<LONG>(hit_rect.GetLeft() *
                               static_cast<REAL>(calc_area.left)),
             static_cast<LONG>(hit_rect.GetTop() *
                               static_cast<REAL>(calc_area.top)),
             static_cast<LONG>(hit_rect.GetRight() *
                               static_cast<REAL>(calc_area.right)),
             static_cast<LONG>(hit_rect.GetBottom() *
                               static_cast<REAL>(calc_area.bottom)) };
}
