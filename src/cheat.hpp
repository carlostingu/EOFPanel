#pragma once

#include "process.hpp"
#include "memory.hpp"

namespace Cheat
{

  inline HANDLE process{};
  inline uintptr_t baseAddress{};

  bool init();

  bool setHealth(int value);

  bool setArmor(int value);

  bool setRiffleAmmo(int value);

  bool setPistolAmmo(int value);
  
  bool setGranade(int value);
  
  bool setDualPistol();
  
  bool setDualPistolAmmo(int value);
}