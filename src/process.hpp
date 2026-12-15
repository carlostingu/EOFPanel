#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <optional>

namespace Process
{

  inline std::optional<PROCESSENTRY32W> getProcessByName(const std::string &name)
  {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(PROCESSENTRY32W);

    auto processName = std::wstring(name.begin(), name.end());

    if (Process32FirstW(snapshot, &entry))
    {
      do
      {
        if (_wcsicmp(entry.szExeFile, processName.c_str()) == 0)
        {
          CloseHandle(snapshot);
          return entry;
        }
      } while (Process32NextW(snapshot, &entry));
    }

    CloseHandle(snapshot);

    return std::nullopt;
  }

  inline HANDLE openProcess(DWORD processId)
  {
    return OpenProcess(
        PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_QUERY_INFORMATION,
        FALSE,
        processId);
  }

  inline std::optional<uintptr_t> getModuleBase(DWORD processId)
  {
    HANDLE snapshot = CreateToolhelp32Snapshot(
        TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32,
        processId);

    if (snapshot == INVALID_HANDLE_VALUE)
    {
      return std::nullopt;
    }

    MODULEENTRY32W entry{};
    entry.dwSize = sizeof(MODULEENTRY32W);

    if (Module32FirstW(snapshot, &entry))
    {
      CloseHandle(snapshot);
      return reinterpret_cast<uintptr_t>(entry.modBaseAddr);
    }

    CloseHandle(snapshot);

    return std::nullopt;
  }
}