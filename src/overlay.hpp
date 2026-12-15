#pragma once

#include "window.hpp"

#include <windows.h>
#include <vector>
#include <mutex>

class Overlay
{
public:
  Overlay() = default;

  bool create(const WindowInfo &info)
  {
    WNDCLASSW wc{};
    wc.lpfnWndProc = windowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"AC_ESP_OVERLAY";

    RegisterClassW(&wc);

    int width = info.width;
    int height = info.height;

    hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        wc.lpszClassName,
        L"ESP Overlay",
        WS_POPUP,
        0, 0,
        width, height,
        nullptr,
        nullptr,
        wc.hInstance,
        this);

    if (!hwnd)
      return false;

    SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);

    ShowWindow(hwnd, SW_SHOW);

    return true;
  }

  void setBoxes(const std::vector<RECT> &newBoxes)
  {
    {
      std::lock_guard<std::mutex> lock(mutex);
      boxes = newBoxes;
    }

    if (hwnd)
      InvalidateRect(hwnd, nullptr, FALSE);
  }

  void run()
  {
    MSG msg{};

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }
  }

private:
  HWND hwnd = nullptr;

  std::vector<RECT> boxes;
  std::mutex mutex;

  static LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
  {
    Overlay *self = reinterpret_cast<Overlay *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    if (msg == WM_NCCREATE)
    {
      auto *cs = reinterpret_cast<CREATESTRUCTW *>(lParam);

      self = static_cast<Overlay *>(cs->lpCreateParams);

      SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }

    if (msg == WM_PAINT)
    {
      PAINTSTRUCT ps{};
      HDC hdc = BeginPaint(hwnd, &ps);

      RECT client{};
      GetClientRect(hwnd, &client);

      HBRUSH black = CreateSolidBrush(RGB(0, 0, 0));
      FillRect(hdc, &client, black);
      DeleteObject(black);

      if (self)
      {
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));

        HGDIOBJ oldPen = SelectObject(hdc, pen);
        HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));

        std::lock_guard<std::mutex> lock(self->mutex);

        for (const auto &box : self->boxes)
        {
          Rectangle(hdc, box.left, box.top, box.right, box.bottom);
        }

        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);

        DeleteObject(pen);
      }

      EndPaint(hwnd, &ps);

      return 0;
    }

    if (msg == WM_DESTROY)
    {
      PostQuitMessage(0);
      return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
  }
};
