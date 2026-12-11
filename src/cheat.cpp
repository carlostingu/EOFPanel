#include "cheat.hpp"

namespace Cheat
{

  bool init()
  {
    auto entry = Process::getProcessByName("ac_client.exe");

    if (entry.has_value())
    {
      process = Process::openProcess(entry->th32ProcessID);
      baseAddress = Process::getModuleBase(entry->th32ProcessID).value();

      return true;
    }

    return false;
  }

  bool setHealth(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017F110,
        0x0,
        0xEC};

    auto result = Memory::resolvePointer(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  bool setBulletproofVest(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017F110,
        0x0,
        0xF0};

    auto result = Memory::resolvePointer(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  bool setRiffleAmmo(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017F110,
        0x0,
        0x140};

    auto result = Memory::resolvePointer(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  bool setPistolAmmo(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017F110,
        0x0,
        0x12C};

    auto result = Memory::resolvePointer(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  bool setDualPistol()
  {
    std::vector<uintptr_t> offsets = {
        0x0017F110,
        0x0,
        0x100};

    auto result = Memory::resolvePointer(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, 1);
    }

    return false;
  }

  bool setDualPistolAmmo(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017F110,
        0x0,
        0x148};

    auto result = Memory::resolvePointer(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  bool setGranade(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017F110,
        0x0,
        0x144};

    auto result = Memory::resolvePointer(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }
}