#include "grid.hpp"

#include <cmath>

void GridItem::startDraw(WTL::CPaintDC &hdc) {
    oldBrush() = static_cast<HBRUSH>(
        SelectObject(hdc, GetStockObject(DC_BRUSH)));
    oldPen() = static_cast<HPEN>(SelectObject(hdc, GetStockObject(DC_PEN)));
}
void GridItem::endDraw(WTL::CPaintDC &hdc) {
    SelectObject(hdc, oldBrush());
    SelectObject(hdc, oldPen());
}

void GridItem::drawGrid(const CRect &calc_area, WTL::CPaintDC &hdc) const {
    hdc.SelectPen(m_border_pen);
    hdc.SelectBrush(m_brush);
    hdc.Rectangle(outerRect(calc_area));
}

void GridItem::hilightGrid(const CRect &calc_area, WTL::CPaintDC &hdc) {
    // 绘制外框
    hdc.SelectPen(m_border_pen);
    hdc.SelectStockBrush(NULL_BRUSH);
    hdc.Rectangle(outerRect(calc_area));

    // 绘制内部
    auto points = calcPoints(calc_area);
    std::vector<DWORD> point_counts(points.size() / 2, 2ul);
    hdc.PolyPolyline(points.data(),
                     point_counts.data(),
                     static_cast<int>(point_counts.size()));

    // 递增偏移
    m_shadow_offset = std::fmod(m_shadow_offset + 1, SHADOW_SPACE);
}