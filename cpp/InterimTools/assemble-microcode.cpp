#include "microassembler/AssembleMicrocode.hpp"

#include <iostream>
#include <string>
#include <vector>


int main(int argc, char* argv[]) {
  return AssembleMicrocode::run(std::vector<std::string>(argv + 1, argv + argc), std::cout, std::cerr);
}
