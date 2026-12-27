#include <iostream>

#include "version.h"

int main() {
  std::cout << "compiler " << compiler::version() << '\n';
  return 0;
}
