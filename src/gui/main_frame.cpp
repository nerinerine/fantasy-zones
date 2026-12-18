#include "main_frame.hpp"
#include "../profile/profile_dir.hpp"

MainFrame::MainFrame()
    : BorderLessWindow<MainFrame>(),
      m_bMsgHandled(),
      m_profile(),
      m_hilight({}),
      m_target_area(std::nullopt),
      m_tray_icon(),
      m_icon_guard(),
      m_profile_paths(getProfilesInDir(L"./profile")) {
    m_profile = loadProfile(m_profile_paths.at(0));
    if (!m_profile) [[unlikely]] {
        spdlog::error("can't load profile");
        std::terminate();
    }
}
