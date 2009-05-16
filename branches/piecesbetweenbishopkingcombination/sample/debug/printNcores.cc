#include "osl/misc/ncores.h"
#include <iostream>

int main(int argc, char *argv[]) {
  int ncores = osl::misc::ncores();
  std::cout << "Number of cores (logical processors): " 
            << ncores << std::endl;
}
