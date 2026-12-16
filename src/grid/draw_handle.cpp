#include "grid.hpp"

// NOLINTBEGIN(performance-unnecessary-value-param):并非值传递
DrawHandle::DrawHandle(WTL::CDCHandle hdc)
    : m_hdc(hdc),
      m_oldBrush(
          static_cast<HBRUSH>(SelectObject(m_hdc, GetStockObject(DC_BRUSH)))),
      m_oldPen(static_cast<HPEN>(SelectObject(m_hdc, GetStockObject(DC_PEN)))) {
}
DrawHandle::~DrawHandle() {
    SelectObject(m_hdc, m_oldBrush);
    SelectObject(m_hdc, m_oldPen);
}
// NOLINTEND(performance-unnecessary-value-param)
