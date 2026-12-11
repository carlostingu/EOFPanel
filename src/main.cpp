#include "cheat.hpp"

#include <iostream>

int main()
{
  auto result = Cheat::init();

  if (result)
  {
    std::cout << "Cheat Running..." << std::endl;
    std::cout << "Press Ctrl+C to exit..." << std::endl;

    while (true)
    {
      Cheat::setHealth(200);
      Cheat::setBulletproofVest(100);
      Cheat::setRiffleAmmo(40);
      // Cheat::setPistolAmmo(20);
      Cheat::setDualPistol();
      Cheat::setDualPistolAmmo(40);
      Cheat::setGranade(10);
    }
  }

  return 0;
}