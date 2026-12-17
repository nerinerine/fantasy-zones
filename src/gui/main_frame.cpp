#include "main_frame.hpp"
#include "../config/config_dir.hpp"

MainFrame::MainFrame()
    : BorderLessWindow<MainFrame>(),
      m_bMsgHandled(),
      m_profile(),
      m_hilight({}),
      m_target_area(std::nullopt),
      m_tray_icon(),
      m_icon_guard(),
      m_profile_paths(getConfigsInDir(L"./profile")) {
    m_profile = loadConfig(m_profile_paths.at(0));
    if (!m_profile) [[unlikely]] {
        spdlog::error("can't load profile");
        std::terminate();
    }
}