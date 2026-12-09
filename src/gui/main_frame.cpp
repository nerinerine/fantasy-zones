#include "main_frame.hpp"

MainFrame::MainFrame(ConfigHandle config)
    : BorderLessWindow<MainFrame>(),
      m_bMsgHandled(),
      m_config(std::move(config)),
      m_hilight({}),
      m_target_area(std::nullopt) {
}

MainFrame::MainFrame(MainFrame &&rhs) : MainFrame(std::move(rhs.m_config)) {
}

MainFrame &MainFrame::operator=(MainFrame &&rhs) {
    if (this == &rhs) {
        return *this;
    }

    m_config = std::move(rhs.m_config);
    return *this;
}