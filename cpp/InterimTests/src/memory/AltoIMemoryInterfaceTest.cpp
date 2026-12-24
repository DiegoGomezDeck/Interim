#include "doctest.h"

#include "fakes/IOAreaFake.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "memory/AltoIMemoryInterface.hpp"
#include "memory/MemoryOperations.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"


static IOAreaFake NO_DEVICES;
static const bool NORMAL      = false;
static const bool NOT_REFRESH = false;

static void advance(AltoIMemoryInterface& memoryInterface, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    memoryInterface.cycle();
  }
}

static void cycleTo(AltoIMemoryInterface& memoryInterface, int memoryCycle) {
  const int marCycle = 1;
  advance(memoryInterface, memoryCycle - marCycle);
}

TEST_CASE("AltoIMemoryInterface _MD in cycle 5 of a reference delivers the word addressed by MAR, loaded in cycle 1 (manual 2.3 rule g, Alto I)") {
  const unsigned short address = 01235;
  const unsigned short word    = 0123456;
  const int            fetch   = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  memory.write(address, word);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  CHECK(memoryInterface.readMD() == word);
}

TEST_CASE("AltoIMemoryInterface _MD in cycle 6 delivers the odd word of the double word addressed by MAR, at MAR OR 1, not MAR XOR 1 as on the Alto II (manual 2.3 rule g, Alto I; ContrAlto 2 MemoryBus.ClockAltoI)") {
  const unsigned short even   = 01234;
  const unsigned short odd    = 01235;
  const unsigned short first  = 0111111;
  const unsigned short second = 0122222;
  const int            fetch  = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  memory.write(even, first);
  memory.write(odd, second);
  SUBCASE("MAR even") {
    AltoIMemoryInterface memoryInterface(&memory);
    memoryInterface.loadMAR(even, Task::EMULATOR, NORMAL, NOT_REFRESH);
    cycleTo(memoryInterface, fetch);
    CHECK(memoryInterface.readMD() == first);
    memoryInterface.cycle();
    CHECK(memoryInterface.readMD() == second);
  }
  SUBCASE("MAR odd") {
    AltoIMemoryInterface memoryInterface(&memory);
    memoryInterface.loadMAR(odd, Task::EMULATOR, NORMAL, NOT_REFRESH);
    cycleTo(memoryInterface, fetch);
    CHECK(memoryInterface.readMD() == second);
    memoryInterface.cycle();
    CHECK(memoryInterface.readMD() == second);
  }
}

TEST_CASE("AltoIMemoryInterface MD_ in cycle 5 of a reference stores the word into the location addressed by MAR (manual 2.3 rule f, Alto I)") {
  const unsigned short address = 01235;
  const unsigned short word    = 0123456;
  const int            store   = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, store);
  memoryInterface.loadMD(word);
  CHECK(memory.read(address) == word);
}

TEST_CASE("AltoIMemoryInterface MD_ in cycles 5 and 6 is the double-word store of the modified Alto Is, into MAR and MAR OR 1 (manual 2.3 rule f, Alto I; ContrAlto 2 MemoryBus.LoadMDAltoI)") {
  const unsigned short even       = 01234;
  const unsigned short odd        = 01235;
  const unsigned short first      = 0111111;
  const unsigned short second     = 0122222;
  const int            firstStore = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  memoryInterface.loadMAR(even, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, firstStore);
  memoryInterface.loadMD(first);
  memoryInterface.cycle();
  memoryInterface.loadMD(second);
  CHECK(memory.read(even) == first);
  CHECK(memory.read(odd) == second);
}

TEST_CASE("AltoIMemoryInterface is not ready for MD_ in cycles 1 to 4 of a reference: the processor suspends until cycle 5 (manual 2.3 rule f and the Alto I simple store example)") {
  const unsigned short address = 01234;
  const int            store   = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MD));
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  for (int cycle = 2; cycle < store; cycle++) {
    CHECK_FALSE(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MD));
  }
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MD));
}

TEST_CASE("AltoIMemoryInterface is not ready for _MD in cycles 1 to 4 of a reference: the processor suspends until cycle 5 (manual 2.3 rule g and the Alto I simple fetch example)") {
  const unsigned short address = 01234;
  const int            fetch   = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::READ_MD));
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  for (int cycle = 2; cycle < fetch; cycle++) {
    CHECK_FALSE(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::READ_MD));
  }
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::READ_MD));
}

TEST_CASE("AltoIMemoryInterface is not ready for MAR_ until cycle 6 of the reference before, as manual 2.3 rule b gives memory cycles of 5 microcycles and the Alto I \"simple store, followed immediately by another memory cycle\" runs MAR_ in cycle 6; ContrAlto 2 waits for cycle 7 (MemoryBus.ClockAltoI)") {
  const unsigned short address = 01234;
  const int            ready   = 6;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MAR));
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  for (int cycle = 2; cycle < ready; cycle++) {
    CHECK_FALSE(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MAR));
  }
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MAR));
  CHECK(memoryInterface.mar() == address);
}

TEST_CASE("AltoIMemoryInterface MAR_ in cycle 6 starts the next reference: its _MD in cycle 5 delivers the word at the new MAR (manual 2.3, the Alto I simple store followed immediately by another memory cycle)") {
  const unsigned short first  = 01234;
  const unsigned short second = 04321;
  const unsigned short word   = 0123456;
  const int            next   = 6;
  const int            fetch  = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  memory.write(second, word);
  memoryInterface.loadMAR(first, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, next);
  memoryInterface.loadMAR(second, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  CHECK(memoryInterface.readMD() == word);
}

TEST_CASE("AltoIMemoryInterface does not latch the fetched words: _MD outside a reference with MAR even delivers 0, as no data strobe answers and the 74H01 drivers NAND _MD with the -MD lines the 330 ohm resistors pull up (Alto I MEM INT p.1, p.3); ContrAlto 2 reads 177777 (MemoryBus.ReadMDAltoI)") {
  const unsigned short address = 01234;
  const unsigned short word    = 0123456;
  const unsigned short zero    = 0;
  const int            ended   = 7;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  memory.write(address, word);
  CHECK(memoryInterface.readMD() == zero);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, ended);
  CHECK(memoryInterface.readMD() == zero);
}

TEST_CASE("AltoIMemoryInterface _MD outside a reference with MAR odd still delivers 177777, ContrAlto 2's value, as DS1 stays enabled and what the idle board's sense amplifiers drive is not in the drawings (Alto I MEM INT p.1, p.3)") {
  const unsigned short address = 01235;
  const unsigned short word    = 0123456;
  const unsigned short allOnes = 0177777;
  const int            ended   = 7;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface memoryInterface(&memory);
  memory.write(address, word);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, ended);
  CHECK(memoryInterface.readMD() == allOnes);
}

TEST_CASE("AltoIMemoryInterface _MD of an I/O address outside a reference delivers what the I/O multiplexers put on -MD for MAR, 0 where none answers, as _MD enables them and no data strobe answers an I/O address (Alto I MEM INT p.1, p.7); ContrAlto 2 reads 177777 (MemoryBus.ReadMDAltoI)") {
  const unsigned short utilin   = 0177030;
  const unsigned short unmapped = 0177041;
  const unsigned short pressed  = 0177673;
  const unsigned short zero     = 0;
  const int            ended    = 7;
  IOAreaFake           devices;
  AltoIMainMemory      memory(&devices);
  devices.write(utilin, pressed);
  SUBCASE("UTILIN") {
    AltoIMemoryInterface memoryInterface(&memory);
    memoryInterface.loadMAR(utilin, Task::EMULATOR, NORMAL, NOT_REFRESH);
    cycleTo(memoryInterface, ended);
    CHECK(memoryInterface.readMD() == pressed);
  }
  SUBCASE("an address no multiplexer decodes") {
    AltoIMemoryInterface memoryInterface(&memory);
    memoryInterface.loadMAR(unmapped, Task::EMULATOR, NORMAL, NOT_REFRESH);
    cycleTo(memoryInterface, ended);
    CHECK(memoryInterface.readMD() == zero);
  }
}

TEST_CASE("AltoIMemoryInterface MD_ outside cycles 5 and 6 stores nothing: before them it is the MAR_ instruction's own MD_, which on the Alto I does not make an XMAR, and after them the reference is over (manual 2.3 rule f, Alto I)") {
  const unsigned short address             = 01234;
  const unsigned short word                = 0123456;
  const unsigned short zero                = 0;
  const int            stores              = 2;
  const int            storeCycles[stores] = {1, 7};
  for (int store = 0; store < stores; store++) {
    AltoIMainMemory      memory(&NO_DEVICES);
    AltoIMemoryInterface memoryInterface(&memory);
    memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
    cycleTo(memoryInterface, storeCycles[store]);
    memoryInterface.loadMD(word);
    CHECK(memory.read(address) == zero);
    CHECK(memory.read(address + 1) == zero);
  }
}

TEST_CASE("AltoIMemoryInterface restored from a snapshot in the middle of a reference ends it as saved: MAR, the task, the cycle and the words fetched") {
  const unsigned short even   = 01234;
  const unsigned short odd    = 01235;
  const unsigned short first  = 0111111;
  const unsigned short second = 0122222;
  const int            fetch  = 5;
  AltoIMainMemory      memory(&NO_DEVICES);
  AltoIMemoryInterface saved(&memory);
  AltoIMemoryInterface restored(&memory);
  memory.write(even, first);
  memory.write(odd, second);
  saved.loadMAR(even, Task::DWT, NORMAL, NOT_REFRESH);
  cycleTo(saved, fetch);
  memory.write(even, 0);
  memory.write(odd, 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.mar() == even);
  CHECK(restored.readMD() == first);
  restored.cycle();
  CHECK(restored.readMD() == second);
  restored.loadMD(first);
  CHECK(memory.read(odd) == first);
}

TEST_CASE("AltoIMemoryInterface _MD of an I/O address in cycle 5 delivers the device word at the time of the _MD, as the I/O multiplexers are enabled by _MD (Alto I MEM INT p.7), where ContrAlto 2 samples it in cycle 4") {
  const unsigned short utilin  = 0177030;
  const unsigned short sampled = 0177777;
  const unsigned short pressed = 0177673;
  const int            changed = 4;
  const int            fetch   = 5;
  IOAreaFake           devices;
  AltoIMainMemory      memory(&devices);
  AltoIMemoryInterface memoryInterface(&memory);
  devices.write(utilin, sampled);
  memoryInterface.loadMAR(utilin, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, changed);
  devices.write(utilin, pressed);
  advance(memoryInterface, fetch - changed);
  CHECK(memoryInterface.readMD() == pressed);
}

TEST_CASE("AltoIMemoryInterface _MD of an I/O address in cycle 6 delivers the device word at MAR OR 1 at the time of the _MD (Alto I MEM INT p.7), where ContrAlto 2 samples it in cycle 5") {
  const unsigned short keyboardWord0 = 0177034;
  const unsigned short keyboardWord1 = 0177035;
  const unsigned short sampled       = 0177777;
  const unsigned short pressed       = 0177577;
  const int            fetch         = 5;
  IOAreaFake           devices;
  AltoIMainMemory      memory(&devices);
  AltoIMemoryInterface memoryInterface(&memory);
  devices.write(keyboardWord1, sampled);
  memoryInterface.loadMAR(keyboardWord0, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  memoryInterface.readMD();
  devices.write(keyboardWord1, pressed);
  memoryInterface.cycle();
  CHECK(memoryInterface.readMD() == pressed);
}
