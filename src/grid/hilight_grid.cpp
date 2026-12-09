#include "grid.hpp"

#include <cmath>

HilightRect::HilightRect(const CRect &rect)
    : m_rect(rect),
      m_shadow_offset(0),
      m_border_pen(CreatePen(PS_INSIDEFRAME, BORDER, COLOR)),
      m_shadow_pen(CreatePen(PS_INSIDEFRAME, SHADOW_WIDTH, COLOR)) {
}

void HilightRect::draw(WTL::CPaintDC &hdc) {
    // 绘制外框
    hdc.SelectPen(m_border_pen);
    hdc.SelectStockBrush(NULL_BRUSH);
    hdc.Rectangle(m_rect);

    // 绘制内部
    auto points = calcPoints();
    std::vector<DWORD> point_counts(points.size() / 2, 2ul);
    hdc.PolyPolyline(points.data(),
                     point_counts.data(),
                     static_cast<int>(point_counts.size()));

    // 递增偏移
    m_shadow_offset = std::fmod(m_shadow_offset + SHADOW_STEP, SHADOW_SPACE);
}