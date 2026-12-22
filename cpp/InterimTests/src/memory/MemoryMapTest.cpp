#include "doctest.h"

#include "memory/MemoryMap.hpp"


TEST_CASE("MemoryMap gives the last 512 words of the address space, from 177000B, to the I/O devices (manual 2.3, appendix G)") {
  CHECK_FALSE(MemoryMap::isIOAddress(0));
  CHECK_FALSE(MemoryMap::isIOAddress(0176777));
  CHECK(MemoryMap::isIOAddress(0177000));
  CHECK(MemoryMap::isIOAddress(0177777));
}
