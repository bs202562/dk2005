#include "WindowInput.h"
#include "RaylibWindow.h"
#include "ClientPlatform/FrameBuffer.h"

#include <windowsx.h>

#include <algorithm>

namespace {

bool IsMouseButtonMessage(UINT message)
{
    return message == WM_LBUTTONDOWN || message == WM_LBUTTONUP ||
           message == WM_RBUTTONDOWN || message == WM_RBUTTONUP ||
           message == WM_MBUTTONDOWN || message == WM_MBUTTONUP;
}

}

CWindowInput::CWindowInput() = default;
CWindowInput::~CWindowInput() = default;

BOOL CWindowInput::Init(HWND window, HINSTANCE, E_EXCLUSIVE)
{
    m_window = window;
    SetMouseMoveLimit(CFrameBuffer::GetScreenWidth(), CFrameBuffer::GetScreenHeight());
    Clear();
    return IsWindow(window);
}

HRESULT CWindowInput::SetAcquire(bool active)
{
    if (m_active != active)
        Clear();
    m_active = active;
    return m_window ? S_OK : S_FALSE;
}

void CWindowInput::Clear()
{
    m_events.clear();
    std::fill_n(m_key, 256, FALSE);
    m_lb_down = m_rb_down = m_cb_down = FALSE;
    m_lb_up = m_rb_up = m_cb_up = FALSE;
}

void CWindowInput::SetMouseEventReceiver(void (*receiver)(E_MOUSE_EVENT, int, int, int))
{
    m_fp_mouse_event_receiver = receiver;
}

void CWindowInput::SetKeyboardEventReceiver(void (*receiver)(E_KEYBOARD_EVENT, DWORD))
{
    m_fp_keyboard_event_receiver = receiver;
}

void CWindowInput::SetMouseMoveLimit(int width, int height)
{
    m_limit_x = (std::max)(1, width);
    m_limit_y = (std::max)(1, height);
}

void CWindowInput::SetMousePosition(int x, int y)
{
    m_mouse_x = (std::max)(0, (std::min)(x, m_limit_x - 1));
    m_mouse_y = (std::max)(0, (std::min)(y, m_limit_y - 1));
}

void CWindowInput::QueueWindowMessage(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (!m_active)
        return;

    switch (message)
    {
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
        m_events.push_back({message, wParam, lParam});
        break;
    case WM_MOUSEMOVE:
        if (!m_events.empty() && m_events.back().message == WM_MOUSEMOVE)
            m_events.back() = {message, wParam, lParam};
        else
            m_events.push_back({message, wParam, lParam});
        break;
    default:
        if (message == WM_MOUSEWHEEL || IsMouseButtonMessage(message))
            m_events.push_back({message, wParam, lParam});
        break;
    }
}

void CWindowInput::UpdateInput()
{
    m_lb_down = m_rb_down = m_cb_down = FALSE;
    m_lb_up = m_rb_up = m_cb_up = FALSE;
    while (!m_events.empty())
    {
        const auto input = m_events.front();
        m_events.pop_front();
        switch (input.message)
        {
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_SYSKEYDOWN:
        case WM_SYSKEYUP:
        {
            // The shortcut and configuration tables store the historical PC scan codes.
            const DWORD flags = HIWORD(input.lParam);
            const bool pressed = (flags & KF_UP) == 0;
            if (pressed && (flags & KF_REPEAT))
                break;
            DWORD scanCode = (flags & 0x7f) | ((flags & KF_EXTENDED) ? 0x80 : 0);
            if (!scanCode)
                scanCode = MapVirtualKeyW(static_cast<UINT>(input.wParam), MAPVK_VK_TO_VSC);
            if (scanCode >= 256) break;
            if (input.wParam == VK_SNAPSHOT)
                scanCode = DIK_SYSRQ;
            m_key[scanCode] = pressed;
            if (m_fp_keyboard_event_receiver)
                m_fp_keyboard_event_receiver(pressed ? KEYDOWN : KEYUP, scanCode);
            break;
        }
        default:
            DispatchMouseMessage(input);
            // The game consumes button edges once per update. Keep a queued
            // release for the next update so even a fast click has two edges.
            if (IsMouseButtonMessage(input.message))
                return;
            break;
        }
    }
}

void CWindowInput::DispatchMouseMessage(const WindowMessage& input)
{
    POINT point{GET_X_LPARAM(input.lParam), GET_Y_LPARAM(input.lParam)};
    if (input.message == WM_MOUSEWHEEL)
        ScreenToClient(m_window, &point);

    RECT bounds{};
    if (!GetClientRect(m_window, &bounds) || bounds.right <= 0 || bounds.bottom <= 0)
        return;

    const bool inside=ClientPlatform::MapPointer(point.x,point.y);
    if(!inside && (input.message==WM_LBUTTONDOWN || input.message==WM_RBUTTONDOWN ||
                   input.message==WM_MBUTTONDOWN || input.message==WM_MOUSEWHEEL)) return;
    m_mouse_x=point.x;
    m_mouse_y=point.y;

    E_MOUSE_EVENT event = MOVE;
    switch (input.message)
    {
    case WM_LBUTTONDOWN: m_lb_down = TRUE; event = LEFTDOWN; break;
    case WM_LBUTTONUP: m_lb_up = TRUE; event = LEFTUP; break;
    case WM_RBUTTONDOWN: m_rb_down = TRUE; event = RIGHTDOWN; break;
    case WM_RBUTTONUP: m_rb_up = TRUE; event = RIGHTUP; break;
    case WM_MBUTTONDOWN: m_cb_down = TRUE; event = CENTERDOWN; break;
    case WM_MBUTTONUP: m_cb_up = TRUE; event = CENTERUP; break;
    case WM_MOUSEWHEEL:
    {
        const int delta = GET_WHEEL_DELTA_WPARAM(input.wParam);
        m_mouse_z += delta;
        event = delta < 0 ? WHEELDOWN : WHEELUP;
        break;
    }
    }

    if (m_fp_mouse_event_receiver)
        m_fp_mouse_event_receiver(event, m_mouse_x, m_mouse_y, m_mouse_z);
}
