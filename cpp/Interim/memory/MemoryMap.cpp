#include "MemoryMap.hpp"


bool MemoryMap::isIOAddress(int address) {
  return address >= FIRST_IO_ADDRESS;
}
