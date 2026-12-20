#include "doctest.h"

#include "fakes/IOAreaFake.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int  TRUE_MEMORY_WORDS = 0177000;
static const bool NORMAL            = false;
static const bool EXTENDED          = true;
static IOAreaFake NO_DEVICES;

TEST_CASE("AltoIMainMemory holds zeros in every true memory location, 0 to 176777B, when it is created, as ContrAlto 2 clears it") {
  const unsigned short  zero = 0;
  const AltoIMainMemory memory(&NO_DEVICES);
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    CHECK(memory.read(address) == zero);
  }
}

TEST_CASE("AltoIMainMemory reads back the word last written at a true memory location") {
  const int            address = 0176777;
  const unsigned short word    = 0123456;
  AltoIMainMemory      memory(&NO_DEVICES);
  memory.write(address, word);
  CHECK(memory.read(address) == word);
}

TEST_CASE("AltoIMainMemory reads and writes the I/O area, 177000B to 177777B, in the devices attached to the memory bus (manual 2.3)") {
  const int            firstIOAddress = 0177000;
  const int            lastIOAddress  = 0177777;
  const unsigned short first          = 0111111;
  const unsigned short last           = 0122222;
  IOAreaFake           devices;
  AltoIMainMemory      memory(&devices);
  memory.write(firstIOAddress, first);
  devices.write(lastIOAddress, last);
  CHECK(devices.read(firstIOAddress) == first);
  CHECK(memory.read(lastIOAddress) == last);
}

TEST_CASE("AltoIMainMemory has no extended memory bank registers: 177740B to 177757B belong to the devices, which ContrAlto 2's Alto I leaves undecoded (manual 2.3 EXTENDED MEMORY is Alto II only)") {
  const int            emulatorBank = 0177740;
  const int            lastBank     = 0177757;
  const unsigned short word         = 000017;
  const unsigned short zero         = 0;
  IOAreaFake           devices;
  AltoIMainMemory      memory(&devices);
  CHECK(memory.read(emulatorBank) == zero);
  memory.write(lastBank, word);
  CHECK(devices.read(lastBank) == word);
  CHECK(memory.read(lastBank) == word);
}

TEST_CASE("AltoIMainMemory is a single bank of 64K: every task's references, normal or extended (MAR_ with MD_), reach the same words") {
  const int            address      = 01234;
  const int            emulatorBank = 0177740;
  const int            ksecBank     = 0177744;
  const unsigned short bank3        = 000017;
  const unsigned short word         = 0123456;
  AltoIMainMemory      memory(&NO_DEVICES);
  memory.write(emulatorBank, bank3);
  memory.write(ksecBank, bank3);
  memory.write(address, word, Task::KSEC, EXTENDED);
  CHECK(memory.read(address, Task::EMULATOR, NORMAL) == word);
  CHECK(memory.read(address, Task::KSEC, NORMAL) == word);
  CHECK(memory.read(address, Task::DWT, EXTENDED) == word);
}

TEST_CASE("AltoIMainMemory keeps its words and its devices' when booting resets the bank registers it does not have") {
  const int            address   = 01234;
  const int            ioAddress = 0177745;
  const unsigned short word      = 0123456;
  IOAreaFake           devices;
  AltoIMainMemory      memory(&devices);
  memory.write(address, word);
  memory.write(ioAddress, word);
  memory.bootstrap();
  CHECK(memory.read(address) == word);
  CHECK(memory.read(ioAddress) == word);
}

TEST_CASE("AltoIMainMemory restored from a snapshot holds the words it was saved with, from 0 to 176777B") {
  const int       first = 0;
  const int       last  = TRUE_MEMORY_WORDS - 1;
  AltoIMainMemory saved(&NO_DEVICES);
  AltoIMainMemory restored(&NO_DEVICES);
  saved.write(first, 0111111);
  saved.write(last, 0122222);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.read(first) == 0111111);
  CHECK(restored.read(last) == 0122222);
}
