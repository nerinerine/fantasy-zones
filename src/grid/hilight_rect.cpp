#include "hilight_rect.hpp"

#include <cmath>

HilightRect::HilightRect(const CRect &rect)
    : m_rect(rect),
      m_shadow_offset(0),
      m_border_pen(CreatePen(PS_INSIDEFRAME, BORDER, COLOR)),
      m_shadow_pen(CreatePen(PS_SOLID, SHADOW_WIDTH, COLOR)) {
}

HilightRect::HilightRect(HilightRect &&rhs) noexcept
    : m_rect(rhs.m_rect),
      m_shadow_offset(0),
      m_border_pen(nullptr),
      m_shadow_pen(nullptr) {
    m_border_pen.Attach(rhs.m_border_pen.Detach());
    m_shadow_pen.Attach(rhs.m_shadow_pen.Detach());
}

HilightRect &HilightRect::operator=(HilightRect &&rhs) noexcept {
    if (this == &rhs) {
        return *this;
    }

    m_rect = rhs.m_rect;
    m_border_pen.Attach(rhs.m_border_pen.Detach());
    m_shadow_pen.Attach(rhs.m_shadow_pen.Detach());
    return *this;
}

HilightRect &HilightRect::operator=(const CRect &rhs) {
    m_rect = rhs;
    return *this;
}

void HilightRect::draw(WTL::CDCHandle hdc) {
    // 绘制外框
    hdc.SelectPen(m_border_pen);
    hdc.SelectStockBrush(NULL_BRUSH);
    hdc.Rectangle(m_rect);

    // 绘制内部
    hdc.SelectPen(m_shadow_pen);
    auto points = calcPoints();
    std::vector<DWORD> point_counts(points.size() / 2, 2ul);
    hdc.PolyPolyline(points.data(),
                     point_counts.data(),
                     static_cast<int>(point_counts.size()));

    // 递增偏移
    m_shadow_offset = std::fmod(m_shadow_offset + SHADOW_STEP, SHADOW_SPACE);
}