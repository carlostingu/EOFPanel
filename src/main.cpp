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
    }
  }

  return 0;
}