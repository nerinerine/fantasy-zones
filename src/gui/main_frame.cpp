#include "main_frame.hpp"

MainFrame::MainFrame(ConfigHandle config)
    : BorderLessWindow<MainFrame>(),
      m_bMsgHandled(),
      m_config(std::move(config)),
      m_hilight({}),
      m_target_area(std::nullopt),
      m_tray_icon(),
      m_icon_guard() {
}