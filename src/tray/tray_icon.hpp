#pragma once
#include <memory>
#include <string>

#include <fmt/format.h>

#include <atltypes.h>
#include <shellapi.h>
#include <strsafe.h>

#include "../helper/events.hpp"

template <unsigned int TYPE_ID> class TrayIcon {
  public:
#ifdef UNICODE
    TrayIcon(HWND hwnd, HICON hicon, std::wstring_view tip_view)
#else
    TrayIcon(HWND hwnd, HICON hicon, std::string_view tip_view)
#endif
        : m_icon_data(std::make_unique<NOTIFYICONDATA>(NOTIFYICONDATA{})) {
        m_icon_data->cbSize = sizeof(NOTIFYICONDATA);
        m_icon_data->hWnd = hwnd;
        m_icon_data->uID = genID();
        m_icon_data->uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
        m_icon_data->uCallbackMessage = WM_TRAYICON; //回调消息
        m_icon_data->hIcon = hicon;

#ifdef UNICODE
        std::wstring tip{ tip_view };
#else
        std::string tip{ tip_view };
#endif

        auto result = StringCchCopy(static_cast<WCHAR *>(m_icon_data->szTip),
                                    ARRAYSIZE(m_icon_data->szTip),
                                    tip.c_str());
        ATLASSERT(SUCCEEDED(result));
    }

    TrayIcon(const TrayIcon &rhs)
        : m_icon_data(std::make_unique<NOTIFYICONDATA>(*rhs.m_icon_data)) {
        m_icon_data->uID = genID();
    }

    TrayIcon(TrayIcon &&rhs)
        : m_icon_data(std::move(rhs.m_icon_data)), m_visible(rhs.m_visible) {
        rhs.m_visible = false;
    }

    TrayIcon &operator=(const TrayIcon &rhs) {
        if (this == &rhs) {
            return *this;
        }
        auto id = m_icon_data->uID;
        *m_icon_data = *rhs.m_icon_data;
        m_icon_data->uID = id;
        return *this;
    }

    TrayIcon &operator=(TrayIcon &&rhs) {
        if (this == &rhs) {
            return *this;
        }

        if (m_visible) {
            remove();
        }

        m_icon_data = std::move(rhs.m_icon_data);
        m_visible = rhs.m_visible;
        rhs.m_visible = false;

        return *this;
    }

    ~TrayIcon() {
        if (m_icon_data && m_visible) {
            remove();
        }
    }

    bool add() {
        if (m_visible) {
            return true;
        }
        if (!m_icon_data || !Shell_NotifyIcon(NIM_ADD, m_icon_data.get()))
            [[unlikely]] {
            fmt::println(stderr, "can't add tray icon");
            return false;
        }
        // 前面忘了后面忘了，总之当年还没那个条件
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-union-access)
        m_icon_data->uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, m_icon_data.get());
        m_visible = true;
        return true;
    }

    void remove() {
        if (!m_visible) {
            return;
        }
        Shell_NotifyIcon(NIM_DELETE, m_icon_data.get());
        m_visible = false;
    }

    NOTIFYICONDATA &data() {
        return *m_icon_data;
    }

    void modify() {
        Shell_NotifyIconW(NIM_MODIFY, m_icon_data.get());
    }

  private:
    // 根据d指导的说法，在部分 Windows 版本的文档中，uID 的 0 到 12 是系统保留值
    static constexpr unsigned int SYSTEM_KEEP_ID = 13;
    static unsigned int genID() {
        static unsigned int val;
        ++val;
        return TYPE_ID + SYSTEM_KEEP_ID + val;
    }
    std::unique_ptr<NOTIFYICONDATA> m_icon_data;
    bool m_visible{};
};