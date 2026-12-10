#pragma once

#include <windows.h>
#include <optional>
#include <vector>
#include <cstdint>

namespace Memory
{

  template <typename T>
  std::optional<T> readMemory(HANDLE process, uintptr_t address)
  {
    T value{};
    SIZE_T bytesRead = 0;

    BOOL success = ReadProcessMemory(
        process,
        reinterpret_cast<LPCVOID>(address),
        &value,
        sizeof(T),
        &bytesRead);

    if (!success || bytesRead != sizeof(T))
    {
      return std::nullopt;
    }

    return value;
  }

  template <typename T>
  bool writeMemory(HANDLE process, uintptr_t address, const T &value)
  {
    SIZE_T bytesWritten = 0;

    BOOL success = WriteProcessMemory(
        process,
        reinterpret_cast<LPVOID>(address),
        &value,
        sizeof(T),
        &bytesWritten);

    return success && bytesWritten == sizeof(T);
  }

  std::optional<uintptr_t> resolvePointer(HANDLE process, uintptr_t baseAddress, const std::vector<uintptr_t> &offsets);
}