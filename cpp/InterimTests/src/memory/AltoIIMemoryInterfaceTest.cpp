#include "doctest.h"

#include "fakes/IOAreaFake.hpp"
#include "fakes/PARTWakeupSpy.hpp"
#include "memory/AltoIIMemoryInterface.hpp"
#include "memory/MemoryOperations.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"


static IOAreaFake NO_DEVICES;
static const bool NORMAL      = false;
static const bool EXTENDED    = true;
static const bool NOT_REFRESH = false;
static const bool REFRESH     = true;

static void advance(AltoIIMemoryInterface& memoryInterface, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    memoryInterface.cycle();
  }
}

static void cycleTo(AltoIIMemoryInterface& memoryInterface, int memoryCycle) {
  const int marCycle = 1;
  advance(memoryInterface, memoryCycle - marCycle);
}

TEST_CASE("AltoIIMemoryInterface _MD in cycle 5 of a reference delivers the word addressed by MAR, loaded in cycle 1 (manual 2.3 rule g, Alto II)") {
  const unsigned short  address = 01234;
  const unsigned short  word    = 0123456;
  const int             fetch   = 5;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(address, word);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  CHECK(memoryInterface.readMD() == word);
}

TEST_CASE("AltoIIMemoryInterface _MD in cycle 6 delivers the other word of the double word, at MAR XOR 1 (manual 2.3 rule g, Alto II)") {
  const unsigned short  address = 01235;
  const unsigned short  other   = 01234;
  const unsigned short  first   = 0111111;
  const unsigned short  second  = 0122222;
  const int             fetch   = 5;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(address, first);
  memory.write(other, second);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  CHECK(memoryInterface.readMD() == first);
  memoryInterface.cycle();
  CHECK(memoryInterface.readMD() == second);
}

TEST_CASE("AltoIIMemoryInterface MD_ in cycle 4 of a reference stores the word into the location addressed by MAR (manual 2.3 rule f, Alto II)") {
  const unsigned short  address = 01234;
  const unsigned short  word    = 0123456;
  const int             store   = 4;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, store);
  memoryInterface.loadMD(word);
  CHECK(memory.read(address) == word);
}

TEST_CASE("AltoIIMemoryInterface MD_ in cycles 3 and 4 is a double-word store, into MAR and MAR XOR 1 (manual 2.3 rule f, Alto II)") {
  const unsigned short  address    = 01235;
  const unsigned short  other      = 01234;
  const unsigned short  first      = 0111111;
  const unsigned short  second     = 0122222;
  const int             firstStore = 3;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, firstStore);
  memoryInterface.loadMD(first);
  memoryInterface.cycle();
  memoryInterface.loadMD(second);
  CHECK(memory.read(address) == first);
  CHECK(memory.read(other) == second);
}

TEST_CASE("AltoIIMemoryInterface double-word exchange: MD_ in cycles 3 and 4 stores the new words, _MD in cycles 5 and 6 delivers the old ones (manual 2.3 EXAMPLES, Alto II)") {
  const unsigned short  address    = 01234;
  const unsigned short  other      = 01235;
  const unsigned short  oldFirst   = 0111111;
  const unsigned short  oldSecond  = 0122222;
  const unsigned short  newFirst   = 0133333;
  const unsigned short  newSecond  = 0144444;
  const int             firstStore = 3;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(address, oldFirst);
  memory.write(other, oldSecond);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, firstStore);
  memoryInterface.loadMD(newFirst);
  memoryInterface.cycle();
  memoryInterface.loadMD(newSecond);
  memoryInterface.cycle();
  CHECK(memoryInterface.readMD() == oldFirst);
  memoryInterface.cycle();
  CHECK(memoryInterface.readMD() == oldSecond);
  CHECK(memory.read(address) == newFirst);
  CHECK(memory.read(other) == newSecond);
}

TEST_CASE("AltoIIMemoryInterface fetches nothing until MAR_ starts a reference: _MD delivers the zero ContrAlto latches on reset") {
  const unsigned short  address = 0;
  const unsigned short  word    = 0123456;
  const unsigned short  zero    = 0;
  const int             cycles  = 10;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(address, word);
  advance(memoryInterface, cycles);
  CHECK(memoryInterface.readMD() == zero);
}

TEST_CASE("AltoIIMemoryInterface is not ready for MAR_ until cycle 6 of the reference before, as ContrAlto ends a reference (manual 2.3 rule b, store example)") {
  const unsigned short  address = 01234;
  const int             ready   = 6;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MAR));
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  for (int cycle = 2; cycle < ready; cycle++) {
    CHECK_FALSE(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MAR));
  }
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MAR));
}

TEST_CASE("AltoIIMemoryInterface is not ready for _MD in cycles 1 to 4 of a reference: the processor suspends until cycle 5 (manual 2.3 rules b and g)") {
  const unsigned short  address = 01234;
  const int             fetch   = 5;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::READ_MD));
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  for (int cycle = 2; cycle < fetch; cycle++) {
    CHECK_FALSE(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::READ_MD));
  }
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::READ_MD));
}

TEST_CASE("AltoIIMemoryInterface is not ready for MD_ in cycles 1 and 2 of a reference: the processor suspends until cycle 3 (manual 2.3 rules b and f, Alto II)") {
  const unsigned short  address    = 01234;
  const int             firstStore = 3;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MD));
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  for (int cycle = 2; cycle < firstStore; cycle++) {
    CHECK_FALSE(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MD));
  }
  CHECK(MemoryOperations::allows(memoryInterface.cycle(), MemoryOperation::LOAD_MD));
}

TEST_CASE("AltoIIMemoryInterface MD_ later than cycle 4 stores nothing (manual 2.3 rule f, Alto II), as ContrAlto ignores it in cycle 5 and after the reference") {
  const unsigned short address = 01234;
  const unsigned short other   = 01235;
  const unsigned short word    = 0123456;
  const unsigned short zero    = 0;
  const int            late    = 5;
  const int            ended   = 6;
  for (int store = late; store <= ended; store++) {
    XMMainMemory          memory(&NO_DEVICES);
    AltoIIMemoryInterface memoryInterface(&memory);
    memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
    cycleTo(memoryInterface, store);
    memoryInterface.loadMD(word);
    CHECK(memory.read(address) == zero);
    CHECK(memory.read(other) == zero);
  }
}

TEST_CASE("AltoIIMemoryInterface latches the fetched words: _MD any time after cycle 5 delivers them (manual 2.3 rule h, Alto II)") {
  const unsigned short  address = 01234;
  const unsigned short  other   = 01235;
  const unsigned short  first   = 0111111;
  const unsigned short  second  = 0122222;
  const int             late    = 9;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(address, first);
  memory.write(other, second);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, late);
  CHECK(memoryInterface.readMD() == first);
  CHECK(memoryInterface.readMD() == second);
}

TEST_CASE("AltoIIMemoryInterface _MD in cycle 5 after one MD_ in cycle 3 delivers the other word of the double word, as ContrAlto does for the Alto II Ethernet microcode") {
  const unsigned short  address    = 01234;
  const unsigned short  other      = 01235;
  const unsigned short  second     = 0122222;
  const unsigned short  word       = 0133333;
  const int             firstStore = 3;
  const int             fetch      = 5;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(other, second);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, firstStore);
  memoryInterface.loadMD(word);
  advance(memoryInterface, fetch - firstStore);
  CHECK(memoryInterface.readMD() == second);
}

TEST_CASE("AltoIIMemoryInterface fetches and stores in the bank of the task that loaded MAR, the alternate one for XMAR_ (manual 2.3 EXTENDED MEMORY)") {
  const unsigned short  address  = 01234;
  const int             ksecBank = 0177744;
  const unsigned short  banks    = 000006;
  const unsigned short  word     = 0123456;
  const unsigned short  other    = 0154321;
  const int             store    = 3;
  const int             fetch    = 5;
  const int             ended    = 6;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(ksecBank, banks);
  memory.write(address, word, Task::KSEC, NORMAL);
  memory.write(address, other, Task::KSEC, EXTENDED);
  memoryInterface.loadMAR(address, Task::KSEC, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  CHECK(memoryInterface.readMD() == word);
  advance(memoryInterface, ended - fetch);
  memoryInterface.loadMAR(address, Task::KSEC, EXTENDED, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  CHECK(memoryInterface.readMD() == other);
  advance(memoryInterface, ended - fetch);
  memoryInterface.loadMAR(address, Task::KSEC, EXTENDED, NOT_REFRESH);
  cycleTo(memoryInterface, store);
  memoryInterface.loadMD(word);
  CHECK(memory.read(address, Task::KSEC, EXTENDED) == word);
  CHECK(memory.read(address) == 0);
}

TEST_CASE("AltoIIMemoryInterface reading MEAR delivers the address of the reference before, whose data phase began in cycle 3 (manual 5.5; AIM 217173G sheet 11, MEAR clocked in T2)") {
  const unsigned short  mear        = 0177024;
  const unsigned short  address     = 01234;
  const unsigned short  zero        = 0;
  const int             beforeLatch = 2;
  const int             latch       = 3;
  const int             fetch       = 5;
  const int             ended       = 6;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, beforeLatch);
  CHECK(memory.read(mear) == zero);
  advance(memoryInterface, latch - beforeLatch);
  CHECK(memory.read(mear) == address);
  advance(memoryInterface, ended - latch);
  memoryInterface.loadMAR(mear, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  CHECK(memoryInterface.readMD() == address);
}

TEST_CASE("AltoIIMemoryInterface wakes PART in cycle 4 of a reference whose double word fails, at T4, after its data phase began in cycle 3 (manual 5.5; AIM 217173G sheet 11 WAKEPART)") {
  const int             mecr           = 0177026;
  const unsigned short  doubleBitWakes = 0177773;
  const unsigned short  address        = 01234;
  const unsigned short  word           = 0123456;
  const unsigned short  bits5And6      = 0003000;
  const int             dataPhase      = 3;
  const int             wakeup         = 4;
  PARTWakeupSpy         part;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.connectPARTWakeup(&part);
  memory.write(mecr, doubleBitWakes);
  memory.write(address, word);
  memory.boards()->write(address, word ^ bits5And6);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, dataPhase);
  CHECK(part.wakeups() == 0);
  advance(memoryInterface, wakeup - dataPhase);
  CHECK(part.wakeups() == 1);
}

TEST_CASE("AltoIIMemoryInterface restored from a snapshot in the middle of a reference ends it as saved: MAR, the task and its extended bank, the cycle and the words fetched") {
  const unsigned short  address      = 01235;
  const unsigned short  other        = 01234;
  const unsigned short  first        = 0111111;
  const unsigned short  second       = 0122222;
  const int             dwtBank      = 0177740 + 011;
  const unsigned short  extendedBank = 1;
  const int             saving       = 4;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface saved(&memory);
  AltoIIMemoryInterface restored(&memory);
  memory.write(dwtBank, extendedBank);
  memory.write(address, first, Task::DWT, EXTENDED);
  memory.write(other, second, Task::DWT, EXTENDED);
  saved.loadMAR(address, Task::DWT, EXTENDED, NOT_REFRESH);
  cycleTo(saved, saving);
  memory.write(address, 0, Task::DWT, EXTENDED);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.mar() == address);
  CHECK(restored.cycle() == MemoryOperation::READ_MD);
  CHECK(restored.readMD() == first);
  restored.cycle();
  CHECK(restored.readMD() == second);
  CHECK(MemoryOperations::allows(restored.cycle(), MemoryOperation::LOAD_MAR));
}

TEST_CASE("AltoIIMemoryInterface restored from a snapshot that says no reference is going on, as those of an Alto that had started none yet say in cycle 0, is ready for MAR_ and stores no MD_") {
  const unsigned short            address    = 0;
  const unsigned short            word       = 0123456;
  const int                       notStarted = 0;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  XMMainMemory                    memory(&NO_DEVICES);
  AltoIIMemoryInterface           memoryInterface(&memory);
  writer.writeBool("referencing", false);
  writer.writeInt("cycle", notStarted);
  SnapshotReader reader(snapshot.get());
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memoryInterface.restoreFrom(&reader);
  memoryInterface.loadMD(word);
  CHECK(memory.read(address) == 0);
  CHECK(memoryInterface.cycle() == MemoryOperation::LOAD_MAR);
}

TEST_CASE("AltoIIMemoryInterface restored from a snapshot between the two MD<- of a double word store writes the other word next") {
  const unsigned short  address = 01234;
  const unsigned short  other   = 01235;
  const unsigned short  word    = 0133333;
  const int             store   = 3;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface saved(&memory);
  AltoIIMemoryInterface restored(&memory);
  saved.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(saved, store);
  saved.loadMD(0);
  SnapshotCopy::copy(saved, &restored);
  restored.cycle();
  restored.loadMD(word);
  CHECK(memory.read(other) == word);
}

TEST_CASE("AltoIIMemoryInterface restored from a snapshot before the data phase of a refresh ends it as a refresh, which leaves MEAR as it was (AIM 217173G sheet 13 HLATCH)") {
  const unsigned short  mear      = 0177024;
  const unsigned short  address   = 01234;
  const unsigned short  zero      = 0;
  const int             saving    = 2;
  const int             dataPhase = 3;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface saved(&memory);
  AltoIIMemoryInterface restored(&memory);
  saved.loadMAR(address, Task::EMULATOR, NORMAL, REFRESH);
  cycleTo(saved, saving);
  SnapshotCopy::copy(saved, &restored);
  advance(restored, dataPhase - saving);
  CHECK(memory.read(mear) == zero);
}

TEST_CASE("AltoIIMemoryInterface takes the emulator reference after the one that stores MECR as the test mode one, as MD_ loads MECR after that reference's data phase began, so a store right after MECR gets its check bits (AIM 217173E sheet 10 A33 TFIRST set by LOADERC; DIAGNOSE1)") {
  const unsigned short  mecr          = 0177026;
  const unsigned short  testMode      = 0175157;
  const unsigned short  testCheckBits = 0054;
  const unsigned short  address       = 01234;
  const unsigned short  word          = 0123456;
  const int             store         = 3;
  const int             ended         = 6;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memoryInterface.loadMAR(mecr, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, store);
  memoryInterface.loadMD(testMode);
  advance(memoryInterface, ended - store);
  memoryInterface.loadMAR(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, store);
  memoryInterface.loadMD(word);
  CHECK(memory.boards()->readCheckBits(address) == testCheckBits);
}

TEST_CASE("AltoIIMemoryInterface _MD of an I/O address delivers the device word at the time of the _MD, as ENINTIO = INTIO AND _MD enables the I/O multiplexer (217173G sh.8 a52), where ContrAlto samples it in cycle 3") {
  const unsigned short  utilin  = 0177030;
  const unsigned short  sampled = 0177777;
  const unsigned short  pressed = 0177673;
  const int             changed = 4;
  const int             fetch   = 5;
  IOAreaFake            devices;
  XMMainMemory          memory(&devices);
  AltoIIMemoryInterface memoryInterface(&memory);
  devices.write(utilin, sampled);
  memoryInterface.loadMAR(utilin, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, changed);
  devices.write(utilin, pressed);
  advance(memoryInterface, fetch - changed);
  CHECK(memoryInterface.readMD() == pressed);
}

TEST_CASE("AltoIIMemoryInterface _MD of an I/O address in cycle 6 delivers the device word at MAR XOR 1 at the time of the _MD (217173G sh.8 ENINTIO), where ContrAlto samples it in cycle 4") {
  const unsigned short  keyboardWord0 = 0177034;
  const unsigned short  keyboardWord1 = 0177035;
  const unsigned short  sampled       = 0177777;
  const unsigned short  pressed       = 0177577;
  const int             fetch         = 5;
  IOAreaFake            devices;
  XMMainMemory          memory(&devices);
  AltoIIMemoryInterface memoryInterface(&memory);
  devices.write(keyboardWord1, sampled);
  memoryInterface.loadMAR(keyboardWord0, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, fetch);
  memoryInterface.readMD();
  devices.write(keyboardWord1, pressed);
  memoryInterface.cycle();
  CHECK(memoryInterface.readMD() == pressed);
}

TEST_CASE("AltoIIMemoryInterface _MD of an I/O address long after the reference delivers the device word at the time of the _MD (217173G sh.8 ENINTIO), where ContrAlto delivers the word it sampled in cycle 3") {
  const unsigned short  utilin  = 0177030;
  const unsigned short  sampled = 0177777;
  const unsigned short  pressed = 0177673;
  const int             late    = 9;
  IOAreaFake            devices;
  XMMainMemory          memory(&devices);
  AltoIIMemoryInterface memoryInterface(&memory);
  devices.write(utilin, sampled);
  memoryInterface.loadMAR(utilin, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, late);
  devices.write(utilin, pressed);
  CHECK(memoryInterface.readMD() == pressed);
}

TEST_CASE("AltoIIMemoryInterface _MD of MEAR delivers the address it holds at the time of the _MD, as the AIM's I/O multiplexer puts MEAR, its input D5, on the bus when ENINTIO = INTIO AND _MD enables it (217173G sh.8 a52, sh.11 a61-a63), where ContrAlto samples it in cycle 3") {
  const unsigned short  mear        = 0177024;
  const unsigned short  sampled     = 01234;
  const unsigned short  referenced  = 04321;
  const int             changed     = 4;
  const int             fetch       = 5;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(sampled, 0);
  memory.write(referenced, 0);
  memory.reference(sampled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memoryInterface.loadMAR(mear, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, changed);
  memory.reference(referenced, Task::EMULATOR, NORMAL, NOT_REFRESH);
  advance(memoryInterface, fetch - changed);
  CHECK(memoryInterface.readMD() == referenced);
}

TEST_CASE("AltoIIMemoryInterface _MD of MESR delivers the error status it holds at the time of the _MD, as MESR's 7438 drivers put it on the bus on _MD-ERR (217174E DIM sh.15 ER(00-15); 217173G sh.8 INTIOX), where ContrAlto samples it in cycle 3") {
  const int             mesr      = 0177025;
  const unsigned short  address   = 01234;
  const unsigned short  word      = 0123456;
  const unsigned short  bits5And6 = 0003000;
  const unsigned short  noErrors  = 0177777;
  const int             changed   = 4;
  const int             fetch     = 5;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(address, word);
  memory.boards()->write(address, word ^ bits5And6);
  memory.reference(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memoryInterface.loadMAR(mesr, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, changed);
  memory.write(mesr, 0);
  advance(memoryInterface, fetch - changed);
  CHECK(memoryInterface.readMD() == noErrors);
}

TEST_CASE("AltoIIMemoryInterface _MD of a bank register delivers it as loaded at the time of the _MD, as the bank register readback is enabled by _MD (216646C sh.6 a1b), where ContrAlto samples it in cycle 3") {
  const int             ksecBank = 0177744;
  const unsigned short  sampled  = 000000;
  const unsigned short  loaded   = 000006;
  const unsigned short  fill     = 0177760;
  const int             changed  = 4;
  const int             fetch    = 5;
  XMMainMemory          memory(&NO_DEVICES);
  AltoIIMemoryInterface memoryInterface(&memory);
  memory.write(ksecBank, sampled);
  memoryInterface.loadMAR(ksecBank, Task::EMULATOR, NORMAL, NOT_REFRESH);
  cycleTo(memoryInterface, changed);
  memory.write(ksecBank, loaded);
  advance(memoryInterface, fetch - changed);
  CHECK(memoryInterface.readMD() == (fill | loaded));
}
