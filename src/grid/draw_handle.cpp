#include "grid.hpp"

HBRUSH &DrawHandle::oldBrush() {
    static HBRUSH val{};
    return val;
};
HPEN &DrawHandle::oldPen() {
    static HPEN val{};
    return val;
}
// NOLINTBEGIN(performance-unnecessary-value-param):并非值传递
void DrawHandle::startDraw(WTL::CDCHandle hdc) {
    oldBrush() = static_cast<HBRUSH>(
        SelectObject(hdc, GetStockObject(DC_BRUSH)));
    oldPen() = static_cast<HPEN>(SelectObject(hdc, GetStockObject(DC_PEN)));
}
void DrawHandle::endDraw(WTL::CDCHandle hdc) {
    SelectObject(hdc, oldBrush());
    SelectObject(hdc, oldPen());
}
// NOLINTEND(performance-unnecessary-value-param)
