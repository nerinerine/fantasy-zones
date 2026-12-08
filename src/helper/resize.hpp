#pragma once
#include <atltypes.h>

inline void resize(CRect &rect, CSize size) {
    rect.right = rect.left + size.cx;
    rect.bottom = rect.top + size.cy;
}