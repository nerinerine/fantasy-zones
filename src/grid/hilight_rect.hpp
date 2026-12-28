#pragma once
#include <vector>

#include "../helper/stdafx.hpp"

class HilightRect {
  public:
    static constexpr int BORDER = 5;
    static constexpr int SHADOW_STEP = 1;
    static constexpr int SHADOW_WIDTH = 2;
    static constexpr int SHADOW_SPACE = 8;
    static constexpr COLORREF COLOR = RGB(118, 159, 240);

    explicit HilightRect(const CRect &rect);
    HilightRect(const HilightRect &) = delete;
    HilightRect(HilightRect &&) noexcept;
    HilightRect &operator=(const HilightRect &) = delete;
    HilightRect &operator=(HilightRect &&) noexcept;
    ~HilightRect() = default;

    HilightRect &operator=(const CRect &);

    void draw(WTL::CDCHandle hdc);

  private:
    [[nodiscard]] std::vector<CPoint> calcPoints() const;
    CRect m_rect;
    int m_shadow_offset{ 0 };
    WTL::CPen m_border_pen;
    WTL::CPen m_shadow_pen;
};