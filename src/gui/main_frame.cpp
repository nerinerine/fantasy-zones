#include "main_frame.hpp"
#include "../helper/default_profile.hpp"
#include "../profile/profile_dir.hpp"

MainFrame::MainFrame(std::shared_ptr<CtrlState> &ctrl_state)
    : BorderLessWindow<MainFrame>(),
      m_bMsgHandled(),
      m_profile(),
      m_hilight({}),
      m_target_area(std::nullopt),
      m_tray_icon(),
      m_icon_guard(),
      m_profile_paths(getProfilesInDir(L"./profile")),
      m_profile_paths_iter(),
      m_ctrl_state(ctrl_state) {
    if (m_profile_paths.empty()) {
        auto default_profile_path = createDefaultProfile();
        if (default_profile_path.empty()) [[unlikely]] {
            spdlog::error("no profile in it");
            std::terminate();
        }
        m_profile_paths.emplace_back(std::move(default_profile_path));
    }
    m_profile_paths_iter = m_profile_paths.cbegin();
    m_profile = loadProfile(*m_profile_paths_iter);
    if (!m_profile) [[unlikely]] {
        std::terminate();
    }
}
