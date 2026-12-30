#include "splash/SplashFile.hpp"

#include <iostream>
#include <string>
#include <vector>


int main(int argc, char* argv[]) {
  return SplashFile::run(std::vector<std::string>(argv + 1, argv + argc), std::cerr);
}
