#pragma once

#include "process.hpp"
#include "memory.hpp"
#include "overlay.hpp"
#include "window.hpp"

#include <iostream>
#include <thread>

namespace Cheat
{

  inline PROCESSENTRY32W entry{};
  inline HANDLE process{};
  inline uintptr_t baseAddress{};

  inline bool setHealth(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017E360,
        0xEC};

    auto result = Memory::resolvePointer<uint32_t>(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  inline bool setShield(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017E360,
        0xF0};

    auto result = Memory::resolvePointer<uint32_t>(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  inline bool setRiffleAmmo(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017E360,
        0x140};

    auto result = Memory::resolvePointer<uint32_t>(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  inline bool setPistolAmmo(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017E360,
        0x12C};

    auto result = Memory::resolvePointer<uint32_t>(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  inline bool setGranade(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017E360,
        0x144};

    auto result = Memory::resolvePointer<uint32_t>(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  inline bool setDualPistol()
  {
    std::vector<uintptr_t> offsets = {
        0x0017E360,
        0x100};

    auto result = Memory::resolvePointer<uint32_t>(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, 1);
    }

    return false;
  }

  inline bool setDualPistolAmmo(int value)
  {
    std::vector<uintptr_t> offsets = {
        0x0017E360,
        0x148};

    auto result = Memory::resolvePointer<uint32_t>(process, baseAddress, offsets);

    if (result.has_value())
    {
      uintptr_t address = result.value();

      return Memory::writeMemory<int>(process, address, value);
    }

    return false;
  }

  inline void setOverlay()
  {
    DWORD processId = entry.th32ProcessID;
    HWND hwnd = Window::findByProcessId(processId);

    if (!hwnd)
    {
      std::cout << "Janela não encontrada" << std::endl;
      return;
    }

    WindowInfo info;
    bool infoWindowObtained = Window::getInfo(hwnd, info);

    if (!infoWindowObtained)
    {
      std::cout << "Não foi possível obter informações da janela" << std::endl;
      return;
    }

    Overlay overlay;
    bool overlayCreated = overlay.create(info);

    if (!overlayCreated)
    {
      std::cout << "Não foi possivel criar o overlay" << std::endl;
      return;
    }

    std::vector<RECT> boxes = {
        {400, 200, 470, 350},
        {600, 250, 680, 410}};

    overlay.setBoxes(boxes);

    overlay.run();
  }

  inline void run()
  {
    auto result = Process::getProcessByName("ac_client.exe");

    if (result.has_value())
    {
      entry = result.value();
      process = Process::openProcess(entry.th32ProcessID);
      baseAddress = Process::getModuleBase(entry.th32ProcessID).value();

      std::cout << "Cheat Running..." << std::endl;
      std::cout << "Press Ctrl+C to exit..." << std::endl;
      
      std::thread overlayThread(setOverlay);
      overlayThread.detach();

      while (true)
      {
        setHealth(200);
        setShield(100);
        setRiffleAmmo(40);
        // setPistolAmmo(20);
        setDualPistol();
        setDualPistolAmmo(40);
        setGranade(10);
      }
    }

    std::cout << "O cheat não inicializou" << std::endl;
  }
}