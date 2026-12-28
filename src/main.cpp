#include <iostream>

#include "version.h"

int main()
{
  std::cout << "grapeX " << compiler::version() << '\n';
  return 0;
}
