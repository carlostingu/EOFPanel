#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <optional>

namespace Process
{

  std::optional<PROCESSENTRY32W> getProcessByName(const std::string &name);

  HANDLE openProcess(DWORD processId);

  std::optional<uintptr_t> getModuleBase(DWORD processId);
}