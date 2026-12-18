#include "ControlRAMSize.hpp"

#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"

#include <stdexcept>


static const OneKRAMConfiguration   ONE_K_RAM;
static const ThreeKRAMConfiguration THREE_K_RAM;

const ControlMemoryConfiguration& ControlRAMSize::named(const std::string& size) {
  if (size == "1K") {
    return ONE_K_RAM;
  }
  if (size == "3K") {
    return THREE_K_RAM;
  }
  throw std::invalid_argument("no control RAM of " + size + ": it is 1K or 3K");
}
