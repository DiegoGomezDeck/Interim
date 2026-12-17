#include "doctest.h"

#include "fakes/IOAreaFake.hpp"
#include "memory/MainMemory.hpp"


static const int  TRUE_MEMORY_WORDS = 0177000;
static IOAreaFake NO_DEVICES;

TEST_CASE("MainMemory holds zeros in every true memory location, 0 to 176777B, when it is created, as ContrAlto clears it on reset") {
  const unsigned short zero = 0;
  const MainMemory     memory(&NO_DEVICES);
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    CHECK(memory.read(address) == zero);
  }
}

TEST_CASE("MainMemory reads back the word last written at a true memory location") {
  const int            address = 0176777;
  const unsigned short word    = 0123456;
  MainMemory           memory(&NO_DEVICES);
  memory.write(address, word);
  CHECK(memory.read(address) == word);
}

TEST_CASE("MainMemory reads the I/O area, 177000B to 177777B, from the devices attached to the memory bus (manual 2.3)") {
  const int            firstIOAddress = 0177000;
  const int            lastIOAddress  = 0177777;
  const unsigned short first          = 0111111;
  const unsigned short last           = 0122222;
  IOAreaFake           devices;
  devices.write(firstIOAddress, first);
  devices.write(lastIOAddress, last);
  const MainMemory memory(&devices);
  CHECK(memory.read(firstIOAddress) == first);
  CHECK(memory.read(lastIOAddress) == last);
}

TEST_CASE("MainMemory writes the I/O area to the devices attached to the memory bus, not to true memory") {
  const int            ioAddress = 0177034;
  const unsigned short word      = 0133333;
  IOAreaFake           devices;
  MainMemory           memory(&devices);
  memory.write(ioAddress, word);
  CHECK(devices.read(ioAddress) == word);
}
