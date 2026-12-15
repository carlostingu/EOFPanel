#pragma once

#include <windows.h>
#include <cstdint>

struct WindowInfo
{
  HWND handle = nullptr;
  int width = 0;
  int height = 0;
  int x = 0;
  int y = 0;
};

namespace Window
{

  struct SearchData
  {
    DWORD processId;
    HWND result;
  };

  inline BOOL CALLBACK enumWindowsProc(HWND hwnd, LPARAM lParam)
  {
    auto *data = reinterpret_cast<SearchData *>(lParam);

    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);

    if (processId != data->processId)
      return TRUE;

    if (!IsWindowVisible(hwnd))
      return TRUE;

    if (GetWindow(hwnd, GW_OWNER) != nullptr)
      return TRUE;

    data->result = hwnd;

    return FALSE;
  }

  inline HWND findByProcessId(DWORD processId)
  {
    SearchData data{processId, nullptr};

    EnumWindows(enumWindowsProc, reinterpret_cast<LPARAM>(&data));

    return data.result;
  }

  inline bool getInfo(HWND hwnd, WindowInfo &info)
  {
    RECT rect{};

    if (!GetClientRect(hwnd, &rect))
      return false;

    POINT point{rect.left, rect.top};

    if (!ClientToScreen(hwnd, &point))
      return false;

    info.handle = hwnd;
    info.width = rect.right - rect.left;
    info.height = rect.bottom - rect.top;
    info.x = point.x;
    info.y = point.y;

    return true;
  }
}
