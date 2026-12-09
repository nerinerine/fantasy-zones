#include "grid.hpp"

HBRUSH &DrawHandle::oldBrush() {
    static HBRUSH val{};
    return val;
};
HPEN &DrawHandle::oldPen() {
    static HPEN val{};
    return val;
}

void DrawHandle::startDraw(WTL::CPaintDC &hdc) {
    oldBrush() = static_cast<HBRUSH>(
        SelectObject(hdc, GetStockObject(DC_BRUSH)));
    oldPen() = static_cast<HPEN>(SelectObject(hdc, GetStockObject(DC_PEN)));
}
void DrawHandle::endDraw(WTL::CPaintDC &hdc) {
    SelectObject(hdc, oldBrush());
    SelectObject(hdc, oldPen());
}
