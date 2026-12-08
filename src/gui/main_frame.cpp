#include "main_frame.hpp"

#include "../config/config_detail.hpp"

MainFrame::MainFrame(std::unique_ptr<Config> config)
    : BorderLessWindow<MainFrame>(),
      m_bMsgHandled(),
      m_config(std::move(config)) {
}

MainFrame::MainFrame(const MainFrame &rhs)
    : MainFrame(std::make_unique<Config>(*(rhs.m_config))) {
}

MainFrame::MainFrame(MainFrame &&rhs) : MainFrame(std::move(rhs.m_config)) {
}

MainFrame &MainFrame::operator=(const MainFrame &rhs) {
    if (this == &rhs) {
        return *this;
    }

    *m_config = *rhs.m_config;
    return *this;
}

MainFrame &MainFrame::operator=(MainFrame &&rhs) {
    if (this == &rhs) {
        return *this;
    }

    m_config = std::move(rhs.m_config);
    return *this;
}