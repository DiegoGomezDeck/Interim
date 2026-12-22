#include "running/AltoRun.hpp"
#include "running/SteadyRunClock.hpp"

#include <iostream>
#include <string>
#include <vector>


int main(int argc, char* argv[]) {
  SteadyRunClock clock;
  return AltoRun::run(std::vector<std::string>(argv + 1, argv + argc), &clock, std::cout, std::cerr);
}
