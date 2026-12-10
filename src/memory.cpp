#include "memory.hpp"

namespace Memory
{

  std::optional<uintptr_t> resolvePointer(
      HANDLE process,
      uintptr_t baseAddress,
      const std::vector<uintptr_t> &offsets)
  {
    if (!process || offsets.empty())
      return std::nullopt;

    uintptr_t address = baseAddress;

    for (size_t i = 0; i < offsets.size(); i++)
    {
      if (address > UINTPTR_MAX - offsets[i])
        return std::nullopt;

      address += offsets[i];

      // Last offset: final address
      if (i == offsets.size() - 1)
        return address;

      uint32_t pointerValue{};
      SIZE_T bytesRead = 0;

      BOOL success = ReadProcessMemory(
          process,
          reinterpret_cast<LPCVOID>(address),
          &pointerValue,
          sizeof(pointerValue),
          &bytesRead);

      if (!success || bytesRead != sizeof(pointerValue))
        return std::nullopt;

      address = static_cast<uintptr_t>(pointerValue);

      if (address == 0)
        return std::nullopt;
    }

    return std::nullopt;
  }
}