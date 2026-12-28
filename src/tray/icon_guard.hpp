#pragma once
#include "../helper/stdafx.hpp"
#include <shellapi.h>

// 用于在文件资源管理器崩溃重启后重新创建托盘图标的类

class IconGuard {
  public:
    explicit IconGuard(NOTIFYICONDATAW *data) : m_bMsgHandled(), m_data(data) {
    }

    LRESULT onTaskbarCreated(UINT uMsg, WPARAM wParam, LPARAM lParam) {
        Shell_NotifyIconW(NIM_DELETE, m_data);
        Shell_NotifyIconW(NIM_ADD, m_data);
        return 0;
    }

    // NOLINTBEGIN
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-value"
#pragma clang diagnostic ignored "-Winconsistent-missing-override"
#endif

    BEGIN_MSG_MAP_EX(IconGuard)
    MESSAGE_HANDLER_EX(getMessageId(), onTaskbarCreated)
    END_MSG_MAP()

#ifdef __clang__
#pragma clang diagnostic pop
#endif
    // NOLINTEND

  private:
    static unsigned int getMessageId() {
        static unsigned int val = RegisterWindowMessage(TEXT("TaskbarCreated"));
        return val;
    }
    NOTIFYICONDATAW *m_data;
};