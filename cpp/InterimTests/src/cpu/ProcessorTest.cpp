#include "doctest.h"

#include "cpu/ALUFunction.hpp"
#include "cpu/AddressModifier.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Processor.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/SRegisterFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "fakes/ClockStopObserverSpy.hpp"
#include "fakes/DispatchMemoryFake.hpp"
#include "fakes/EthernetInterfaceSpy.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/MouseSpy.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "fakes/SIOBoardSpy.hpp"
#include "fakes/TaskSpecificFunctionsSpy.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "system/AltoISystemType.hpp"
#include "words/Word16.hpp"

#include <map>
#include <stdexcept>
#include <string>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

static const int          RSEL_OFFSET    = 27;
static const int          ALUF_OFFSET    = 23;
static const int          BS_OFFSET      = 20;
static const int          F1_OFFSET      = 16;
static const int          F2_OFFSET      = 12;
static const int          LOAD_T_OFFSET  = 11;
static const int          LOAD_L_OFFSET  = 10;
static const int          EMULATOR_START = 0;
static const int          ORBIT_START    = 1;
static const int          TASK_COUNT     = 16;
static const int          KSEC_START     = 4;
static const int          R0             = 0;
static const unsigned int NO_OPERATION   = 0;
static const bool         LOAD           = true;
static const bool         KEEP           = false;

static unsigned int fieldBits(int value, int offset) {
  return (unsigned int) value << offset;
}

static unsigned int flagBit(bool flag, int offset) {
  return flag ? 1u << offset : 0u;
}

static unsigned int microInstructionWord(int rsel, ALUFunction aluf, BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2, bool loadT, bool loadL) {
  return fieldBits(rsel, RSEL_OFFSET) | fieldBits((int) aluf, ALUF_OFFSET) | fieldBits((int) bs, BS_OFFSET) |
         fieldBits((int) f1, F1_OFFSET) | fieldBits((int) f2, F2_OFFSET) |
         flagBit(loadT, LOAD_T_OFFSET) | flagBit(loadL, LOAD_L_OFFSET);
}

static unsigned int withNext(unsigned int word, int next) {
  return word | (unsigned int) next;
}

static const unsigned int TASK_SWITCH = microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::TASK, SpecialFunction2::NONE, KEEP, KEEP);

class MicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  const MicroInstruction                _noOperation;
  std::map<int, const MicroInstruction> _instructions;
  mutable int                           _lastRead;

public:
  MicroInstructionMemoryFake() :
  _noOperation(NO_OPERATION),
  _instructions(),
  _lastRead(-1)
  {
  }

  int lastRead() const {
    return _lastRead;
  }

  void store(int address, unsigned int word) {
    _instructions.erase(address);
    _instructions.emplace(address, MicroInstruction(word));
  }

  const MicroInstruction& read(int address) const override {
    _lastRead = address;
    const std::map<int, const MicroInstruction>::const_iterator found = _instructions.find(address);
    return found == _instructions.end() ? _noOperation : found->second;
  }
};

class ConstantMemoryFake : public ConstantMemory {
private:
  static const unsigned short ALL_ONES = 0177777;

  std::map<int, unsigned short> _constants;

public:
  ConstantMemoryFake() :
  _constants()
  {
  }

  void store(int address, unsigned short constant) {
    _constants[address] = constant;
  }

  unsigned short read(int address) const override {
    const std::map<int, unsigned short>::const_iterator found = _constants.find(address);
    return found == _constants.end() ? ALL_ONES : found->second;
  }
};

static const ConstantMemoryFake NO_CONSTANTS;
static IOAreaFake               NO_DEVICES;

static const int MI_100B = 0100;
static const int MI_101B = 0101;
static const int MI_102B = 0102;
static const int MI_103B = 0103;
static const int MI_104B = 0104;
static const int MI_105B = 0105;

static void storeManualBranchingExample(MicroInstructionMemoryFake& memory, SpecialFunction2 f2) {
  memory.store(EMULATOR_START, withNext(NO_OPERATION, MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, f2, KEEP, KEEP), MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  memory.store(MI_103B, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
}

TEST_CASE("Processor L<-R5 reads R5 onto the BUS and loads L with it through ALUF BUS") {
  const int                  r5   = 5;
  const unsigned short       word = 0x1234;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, word);
  processor.cycle();
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor L<-BUS with BS NONE loads L with the idle BUS, all ones") {
  const int                  r5      = 5;
  const unsigned short       word    = 0x1234;
  const unsigned short       allOnes = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, word);
  processor.cycle();
  CHECK(processor.registers().l() == allOnes);
}

TEST_CASE("Processor L<-R5+T loads L with the ALU sum of the BUS and T") {
  const int                  r5    = 5;
  const unsigned short       r     = 0x1234;
  const unsigned short       t     = 0x5678;
  const unsigned short       total = 0x68AC;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS_PLUS_T, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.loadableRegisters().loadT(t);
  processor.cycle();
  CHECK(processor.registers().l() == total);
}

TEST_CASE("Processor keeps L when LoadL is clear") {
  const int                  r5 = 5;
  const unsigned short       r  = 0x1234;
  const unsigned short       l  = 0x4321;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.loadableRegisters().loadL(l);
  processor.cycle();
  CHECK(processor.registers().l() == l);
}

TEST_CASE("Processor T<-R5+1 loads T from the ALU, because ALUF BUS+1 loads T from the ALU") {
  const int                  r5       = 5;
  const unsigned short       r           = 0x1234;
  const unsigned short       incremented = 0x1235;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS_PLUS_1, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.cycle();
  CHECK(processor.registers().t() == incremented);
}

TEST_CASE("Processor T<-R5 with ALUF BUS+T loads T from the BUS, while L gets the sum computed with the old T") {
  const int                  r5    = 5;
  const unsigned short       r     = 0x1234;
  const unsigned short       t     = 0x5678;
  const unsigned short       total = 0x68AC;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS_PLUS_T, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.loadableRegisters().loadT(t);
  processor.cycle();
  CHECK(processor.registers().t() == r);
  CHECK(processor.registers().l() == total);
}

TEST_CASE("Processor R5<-L with BS LOAD_R loads R5 with L through the shifter") {
  const int                  r5 = 5;
  const unsigned short       l  = 0x4321;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadL(l);
  processor.cycle();
  CHECK(processor.registers().r(r5) == l);
}

TEST_CASE("Processor R5<-L LSH 1 loads R5 with L shifted left by the F1 shift") {
  const int                  r5      = 5;
  const unsigned short       l       = 0x8421;
  const unsigned short       shifted = 0x0842;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::L_LSH_1, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadL(l);
  processor.cycle();
  CHECK(processor.registers().r(r5) == shifted);
}

TEST_CASE("Processor shifts the L the instruction begins with, even when the same instruction loads L") {
  const int                  r5      = 5;
  const unsigned short       l       = 0x8421;
  const unsigned short       shifted = 0x0842;
  const unsigned short       t       = 0x5678;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::T, BusSource::LOAD_R, SpecialFunction1::L_LSH_1, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadL(l);
  processor.loadableRegisters().loadT(t);
  processor.cycle();
  CHECK(processor.registers().r(r5) == shifted);
  CHECK(processor.registers().l() == t);
}

TEST_CASE("Processor F1 CONSTANT puts on the BUS the constant ROM word addressed by RSELECT.BS (manual 2.1, 2.2)") {
  const int                  r5       = 5;
  const int                  r5None   = 052;
  const unsigned short       constant = 0x1234;
  const unsigned short       r        = 0x4321;
  MicroInstructionMemoryFake memory;
  ConstantMemoryFake         constants;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::CONSTANT, SpecialFunction2::NONE, KEEP, LOAD));
  constants.store(r5None, constant);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.cycle();
  CHECK(processor.registers().l() == constant);
}

TEST_CASE("Processor F2 CONSTANT puts on the BUS the constant ROM word addressed by RSELECT.BS, as F1 CONSTANT does (manual 2.1)") {
  const int                  r5       = 5;
  const int                  r5ReadR  = 050;
  const unsigned short       constant = 0x1234;
  const unsigned short       r        = 0x4321;
  MicroInstructionMemoryFake memory;
  ConstantMemoryFake         constants;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::CONSTANT, KEEP, LOAD));
  constants.store(r5ReadR, constant);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.cycle();
  CHECK(processor.registers().l() == constant);
}

TEST_CASE("Processor F1 CONSTANT with BS RName_ loads no R: bus source decoding is not performed with F1=7 or F2=7 (manual 2.1)") {
  const int                  r5 = 5;
  const unsigned short       r  = 0x4321;
  const unsigned short       l  = 0x1234;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::CONSTANT, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.loadableRegisters().loadL(l);
  processor.cycle();
  CHECK(processor.registers().r(r5) == r);
}

TEST_CASE("Processor F1 CONSTANT uses BS 3 to 7 only as part of the constant ROM address, not as bus sources (manual 2.1)") {
  const int firstUnemulatedSource = 3;
  const int sources               = 8;
  const int r5                    = 5;
  for (int bs = firstUnemulatedSource; bs < sources; bs++) {
    const unsigned short       constant = (unsigned short) (0x1230 + bs);
    MicroInstructionMemoryFake memory;
    ConstantMemoryFake         constants;
    memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, (BusSource) bs, SpecialFunction1::CONSTANT, SpecialFunction2::NONE, KEEP, LOAD));
    constants.store((r5 << 3) | bs, constant);
    XMMainMemory mainMemory(&NO_DEVICES);
    Processor    processor(&memory, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.cycle();
    CHECK(processor.registers().l() == constant);
  }
}

TEST_CASE("Processor MAR_ loads MAR from the ALU output, starting a main memory reference (manual 2.1, 2.3)") {
  const int                  r5          = 5;
  const unsigned short       r           = 01233;
  const unsigned short       incremented = 01234;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS_PLUS_1, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.cycle();
  CHECK(processor.memoryInterface().mar() == incremented);
}

TEST_CASE("Processor makes MAR_ with RSELECT 37 a refresh reference, in any task, which MEAR ignores (manual 2.3 rule d; AIM 217173G sheet 7 SELR)") {
  const int                  r5        = 5;
  const int                  r37       = 037;
  const int                  mear      = 0177024;
  const unsigned short       address   = 01234;
  const unsigned short       refreshed = 02345;
  const int                  cycles    = 12;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(r37, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_101B));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, address);
  processor.loadableRegisters().loadR(r37, refreshed);
  for (int cycle = 0; cycle < cycles; cycle++) {
    processor.cycle();
  }
  CHECK(processor.mpc(Task::EMULATOR) == MI_101B);
  CHECK(mainMemory.read(mear) == address);
}

TEST_CASE("Processor _MD in cycle 5 of a reference puts the fetched word on the BUS (manual 2.3 rule g, Alto II)") {
  const int                  r5      = 5;
  const unsigned short       address = 01234;
  const unsigned short       word    = 0123456;
  const int                  fetch   = 5;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, withNext(NO_OPERATION, MI_103B));
  memory.store(MI_103B, microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  mainMemory.write(address, word);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < fetch; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor suspends _MD in cycles 3 and 4 of a reference, repeating it until cycle 5: the Alto II simple fetch MAR_, REQUIRED, SUSPEND, SUSPEND, _MD (manual 2.3)") {
  const int                  r5        = 5;
  const unsigned short       address   = 01234;
  const unsigned short       word      = 0123456;
  const unsigned short       zero      = 0;
  const int                  suspended = 4;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(MI_102B, withNext(NO_OPERATION, MI_103B));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  mainMemory.write(address, word);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < suspended; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == zero);
  CHECK(processor.mpc(Task::EMULATOR) == MI_102B);
  processor.cycle();
  CHECK(processor.registers().l() == word);
  CHECK(processor.mpc(Task::EMULATOR) == MI_103B);
}

TEST_CASE("Processor _MD and MD_ in one microinstruction leave the word select where it was, as the AIM's word-select flip-flop a2b toggles on STORE' XOR _MD', so the next _MD delivers the same word of the double word again (217173G sheet 13 a2b), where Interim 28da092c and ContrAlto 2 delivered the other word") {
  const int                  r5           = 5;
  const unsigned short       address      = 01234;
  const unsigned short       firstWord    = 0123456;
  const unsigned short       otherWord    = 054321;
  const int                  readAndStore = 5;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, withNext(NO_OPERATION, MI_103B));
  memory.store(MI_103B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD, KEEP, LOAD), MI_104B));
  memory.store(MI_104B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_105B));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  mainMemory.write(address, firstWord);
  mainMemory.write(address + 1, otherWord);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < readAndStore; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == firstWord);
  processor.cycle();
  CHECK(processor.registers().l() == firstWord);
}

TEST_CASE("Processor MD_ in cycle 4 of a reference stores the BUS into the word addressed by MAR: the Alto II simple store MAR_, REQUIRED, OPTIONAL, MD_ (manual 2.3)") {
  const int                  r5      = 5;
  const int                  r6      = 6;
  const unsigned short       address = 01234;
  const unsigned short       word    = 0123456;
  const int                  store   = 4;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, address);
  processor.loadableRegisters().loadR(r6, word);
  for (int cycle = 0; cycle < store; cycle++) {
    processor.cycle();
  }
  CHECK(mainMemory.read(address) == word);
}

TEST_CASE("Processor suspends MD_ in cycle 2 of a reference and stores in cycle 3, as ContrAlto runs the boot microcode's MAR_ at 0 and MD_ at 522B (manual 2.3 rules a, b and f)") {
  const int                  r5       = 5;
  const int                  r6       = 6;
  const unsigned short       address  = 01234;
  const unsigned short       word     = 0123456;
  const unsigned short       zero     = 0;
  const int                  suspends = 2;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, address);
  processor.loadableRegisters().loadR(r6, word);
  for (int cycle = 0; cycle < suspends; cycle++) {
    processor.cycle();
  }
  CHECK(mainMemory.read(address) == zero);
  processor.cycle();
  CHECK(mainMemory.read(address) == word);
}

TEST_CASE("Processor stores the constant with MD_ in cycle 3 when BS is _MD and F1 is CONSTANT: bus source decoding is not performed with a constant (manual 2.1, 2.3 rules b and f)") {
  const int                  r5       = 5;
  const int                  r0BS5    = 05;
  const unsigned short       address  = 01234;
  const unsigned short       constant = 0123456;
  const unsigned short       zero     = 0;
  const int                  suspends = 2;
  MicroInstructionMemoryFake memory;
  ConstantMemoryFake         constants;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::CONSTANT, SpecialFunction2::LOAD_MD, KEEP, KEEP), MI_101B));
  constants.store(r0BS5, constant);
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < suspends; cycle++) {
    processor.cycle();
  }
  CHECK(mainMemory.read(address) == zero);
  processor.cycle();
  CHECK(mainMemory.read(address) == constant);
}

TEST_CASE("Processor suspends MAR_ until cycle 6 of the reference before: the Alto II store MAR_, REQUIRED, MD_, SUSPEND, SUSPEND, MAR_ (manual 2.3)") {
  const int                  r5        = 5;
  const int                  r7        = 7;
  const unsigned short       first     = 01234;
  const unsigned short       second    = 04321;
  const int                  suspended = 5;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD, KEEP, KEEP), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(r7, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_103B));
  memory.store(MI_103B, withNext(NO_OPERATION, MI_103B));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, first);
  processor.loadableRegisters().loadR(r7, second);
  for (int cycle = 0; cycle < suspended; cycle++) {
    processor.cycle();
  }
  CHECK(processor.memoryInterface().mar() == first);
  processor.cycle();
  CHECK(processor.memoryInterface().mar() == second);
}

TEST_CASE("Processor built as an Alto I stores in cycle 5 and runs the next MAR_ in cycle 6: the Alto I simple store, followed immediately by another memory cycle, MAR_, REQUIRED, SUSPEND, SUSPEND, MD_, MAR_ (manual 2.3)") {
  const int                  r5        = 5;
  const int                  r7        = 7;
  const unsigned short       first     = 01234;
  const unsigned short       second    = 04321;
  const int                  suspended = 5;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(r7, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD, KEEP, KEEP), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(r7, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_103B));
  memory.store(MI_103B, withNext(NO_OPERATION, MI_103B));
  AltoIMainMemory            mainMemory(&NO_DEVICES);
  const AltoISystemType      altoI;
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &altoI, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, first);
  processor.loadableRegisters().loadR(r7, second);
  for (int cycle = 0; cycle < suspended; cycle++) {
    processor.cycle();
  }
  CHECK(mainMemory.read(first) == second);
  CHECK(processor.memoryInterface().mar() == first);
  processor.cycle();
  CHECK(processor.memoryInterface().mar() == second);
}

TEST_CASE("Processor XMAR_, MAR_ with MD_, starts an extended memory reference and stores nothing (manual 2.3 EXTENDED MEMORY), in bank 0 as booting clears the bank registers") {
  const int                  r5      = 5;
  const unsigned short       address = 01234;
  const unsigned short       zero    = 0;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::LOAD_MD, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, address);
  processor.cycle();
  CHECK(processor.memoryInterface().mar() == address);
  CHECK(mainMemory.read(address) == zero);
}

TEST_CASE("Processor XMAR_ starts a reference in the alternate bank of the emulator's bank register, MAR_ in its normal bank (manual 2.3 EXTENDED MEMORY)") {
  const int                  r5           = 5;
  const unsigned short       address      = 01234;
  const int                  emulatorBank = 0177740;
  const unsigned short       banks        = 000001;
  const unsigned short       normal       = 0111111;
  const unsigned short       alternate    = 0122222;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::LOAD_MD, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, withNext(NO_OPERATION, MI_103B));
  memory.store(MI_103B, microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  mainMemory.write(emulatorBank, banks);
  mainMemory.write(address, normal);
  mainMemory.write(address, alternate, Task::EMULATOR, true);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < 5; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == alternate);
}

TEST_CASE("Processor MAR_ in a task other than the emulator starts a reference in the normal bank of that task's bank register (manual 2.3 EXTENDED MEMORY)") {
  const int                  r5       = 5;
  const unsigned short       address  = 01234;
  const int                  ksecBank = 0177744;
  const unsigned short       banks    = 000004;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(KSEC_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, microInstructionWord(r5, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy   ksec(0);
  processor.connect(Task::KSEC, &ksec);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  mainMemory.write(ksecBank, banks);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < 5; cycle++) {
    processor.cycle();
  }
  CHECK(mainMemory.read(address, Task::KSEC, false) == 0177777);
  CHECK(mainMemory.read(address) == 0);
}

TEST_CASE("Processor _MD ANDs onto the BUS the constant ROM word addressed by RSELECT.BS, a mask (manual 2.1 BUS SOURCES, 2.2)") {
  const int                  r5       = 5;
  const int                  r5ReadMD = 055;
  const unsigned short       address  = 01234;
  const unsigned short       word     = 0123456;
  const unsigned short       mask     = 0177400;
  const unsigned short       masked   = 0123400;
  const int                  fetch    = 5;
  MicroInstructionMemoryFake memory;
  ConstantMemoryFake         constants;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  constants.store(r5ReadMD, mask);
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  mainMemory.write(address, word);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < fetch; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == masked);
}

TEST_CASE("Processor _MOUSE puts the MOUSE bits of the connected mouse on BUS[12-15], ANDed with the constant ROM word addressed by RSELECT.BS, as MRT's SINK_ MOUSE, BUS with $M17 (manual 2.1, 2.2)") {
  const int                  r5        = 5;
  const int                  r5Mouse   = 056;
  const unsigned short       m17       = 017;
  const int                  xMinusOne = 3;
  const unsigned short       movedLeft = 3;
  MicroInstructionMemoryFake memory;
  ConstantMemoryFake         constants;
  MouseSpy                   mouse(xMinusOne);
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_MOUSE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  constants.store(r5Mouse, m17);
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.connectMouse(&mouse);
  processor.cycle();
  CHECK(processor.registers().l() == movedLeft);
  CHECK(mouse.reads() == 1);
}

TEST_CASE("Processor runs the emulator's task-specific F1 14B as no function, as no board decodes it for the emulator: L is loaded and the emulator goes on to NEXT (manual 8.7, appendix A; 218094B sheet 13), where Interim halted") {
  const int                  r5   = 5;
  const unsigned short       word = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::TASK_SPECIFIC_14, SpecialFunction2::NONE, KEEP, LOAD), MI_100B));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, word);
  processor.cycle();
  CHECK_FALSE(processor.isHalted());
  CHECK(processor.registers().l() == word);
  CHECK(processor.onDeckAddress() == MI_100B);
}

TEST_CASE("Processor RSNF ANDs onto the BUS, before the ALU, the word the Ethernet interface drives: its host address on BUS[8-15], ones on BUS[0-7] (manual 3.4)") {
  const unsigned short       hostAddress = 0177442;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, EmulatorFunctions::RSNF, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  EthernetInterfaceSpy       ethernet(hostAddress);
  processor.connectEthernet(&ethernet);
  processor.cycle();
  CHECK(processor.registers().l() == hostAddress);
}

TEST_CASE("Processor RSNF leaves the BUS all ones without an Ethernet interface (manual 3.4)") {
  const int                  r5   = 5;
  const unsigned short       word = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::RSNF, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, word);
  processor.cycle();
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor STARTF gives the BUS to the Ethernet interface whenever BUS[14-15], the bits its I/O command flip flops take, are not zero, whatever the bits other devices interpret, and ignores 0 there (manual 7.1, 3.4 SIO; Ethernet schematic 216323E sheet 7; ContrAlto 2 differs, giving it only 1 to 3)") {
  const int                  r5                = 5;
  const int                  rows              = 8;
  const unsigned short       buses[rows]       = {0, 1, 2, 3, 6, 041, 077774, 077776};
  const int                  startfs[rows]     = {0, 1, 1, 1, 1, 1, 0, 1};
  const unsigned short       startfBuses[rows] = {0, 1, 2, 3, 6, 041, 0, 077776};
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::STARTF, SpecialFunction2::NONE, KEEP, LOAD));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    EthernetInterfaceSpy       ethernet(0);
    processor.connectEthernet(&ethernet);
    processor.loadableRegisters().loadR(r5, buses[row]);
    processor.cycle();
    CHECK(ethernet.startfs() == startfs[row]);
    CHECK(ethernet.startfBus() == startfBuses[row]);
  }
}

TEST_CASE("Processor STARTF for the Orbit (4) signals no device, as on an Alto with no Orbit controller board plugged in (manual 1.0 options, 3.3 SIO, appendix C)") {
  const int                  r5    = 5;
  const unsigned short       orbit = 4;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::STARTF, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  EthernetInterfaceSpy       ethernet(0);
  processor.connectEthernet(&ethernet);
  processor.loadableRegisters().loadR(r5, orbit);
  processor.cycle();
  CHECK(processor.registers().l() == orbit);
  CHECK(ethernet.startfs() == 0);
}

TEST_CASE("Processor STARTF for the Trident (20B resets Run-Enable, 40B sets it) signals no device, as on an Alto with no Trident controller board plugged in (manual 3.3 SIO, appendix C; Alto Trident memo section 4)") {
  const int                  r5          = 5;
  const int                  rows        = 2;
  const unsigned short       buses[rows] = {020, 040};
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::STARTF, SpecialFunction2::NONE, KEEP, LOAD));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    EthernetInterfaceSpy       ethernet(0);
    processor.connectEthernet(&ethernet);
    processor.loadableRegisters().loadR(r5, buses[row]);
    processor.cycle();
    CHECK(processor.registers().l() == buses[row]);
    CHECK(ethernet.startfs() == 0);
  }
}

TEST_CASE("Processor STARTF gives the BUS to every optional board connected for SIO, each of which decodes its own bits, as the Trident (20B, 40B) and the Orbit (4) boards do (manual 1.0 options, 3.3 SIO 'bits of AC0 must be 1 in order to signal devices', appendix C)") {
  const int                  r5  = 5;
  const unsigned short       bus = 044;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::STARTF, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  SIOBoardSpy                trident;
  SIOBoardSpy                orbit;
  processor.connectSIOBoard(&trident);
  processor.connectSIOBoard(&orbit);
  processor.loadableRegisters().loadR(r5, bus);
  processor.cycle();
  CHECK(trident.startfs()   == 1);
  CHECK(trident.startfBus() == bus);
  CHECK(orbit.startfs()     == 1);
  CHECK(orbit.startfBus()   == bus);
}

static const unsigned short SOFTWARE_BOOT    = 0100000;
static const int            BOOTING          = 010;
static const int            AFTER_BOOTING    = 011;
static const int            R_SOFTWARE_BOOT  = 5;
static const int            RESET_CYCLES     = 16;
static const unsigned int   STARTF_FROM_R5   = microInstructionWord(R_SOFTWARE_BOOT, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::STARTF, SpecialFunction2::NONE, KEEP, KEEP);

TEST_CASE("Processor STARTF with BUS[0] set, a software boot, starts the emulator again at its task number, 0, once the emulator's next microinstruction has run, whose NEXT it does not follow (manual 9.2.2 silent boot; ContrAlto 2 EmulatorTask STARTF, CPU.SoftReset)") {
  const int                  r6     = 6;
  const unsigned short       marker = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), AFTER_BOOTING));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.loadableRegisters().loadR(r6, marker);
  processor.cycle();
  CHECK(processor.onDeckAddress() == BOOTING);
  processor.cycle();
  CHECK(processor.registers().l() == marker);
  CHECK(processor.onDeckTask() == Task::EMULATOR);
  CHECK(processor.onDeckAddress() == EMULATOR_START);
  CHECK(processor.mpc(Task::EMULATOR) == BOOTING);
}

TEST_CASE("Processor completes a software boot by starting every task again at its task number, as at power-up (manual 9.2.2 silent boot; ContrAlto 2 CPU.SoftReset, Task.SoftReset)") {
  const int                  afterTask  = 010;
  const int                  sio        = 011;
  const int                  ksecTask   = 030;
  const int                  ksecAfter  = 031;
  const int                  ksecResume = 032;
  const int                  ksecCycles = 4;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, afterTask));
  memory.store(afterTask, withNext(NO_OPERATION, sio));
  memory.store(KSEC_START, withNext(NO_OPERATION, ksecTask));
  memory.store(ksecTask, withNext(TASK_SWITCH, ksecAfter));
  memory.store(ksecAfter, withNext(NO_OPERATION, ksecResume));
  memory.store(sio, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(NO_OPERATION, AFTER_BOOTING));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.priorityEncoder()->removeWakeup(Task::KSEC);
  for (int cycle = 0; cycle < ksecCycles; cycle++) {
    processor.cycle();
  }
  CHECK(processor.onDeckAddress() == BOOTING);
  CHECK(processor.mpc(Task::KSEC) == ksecResume);
  processor.cycle();
  for (int task = 0; task < TASK_COUNT; task++) {
    if (task != (int) Task::EMULATOR) {
      CHECK(processor.mpc((Task) task) == task);
    }
  }
}

TEST_CASE("Processor RMR<- loads the reset mode register from the ALU output, not the BUS, as the CRAM board's 74166 RMR shift registers load from IBUS, the 74S04-buffered ALU output (Alto I CRAM p.33, p.36; 216643A sheet 6 IBUS, sheet 13 U66, U78), where the manual 8.4 says the processor bus and Interim 28da092c and ContrAlto 2 loaded the BUS: RMR<- R7 with ALUF T loads T") {
  const int                  r7    = 7;
  const unsigned short       r     = 0123;
  const unsigned short       t     = 0177776;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r7, ALUFunction::T, BusSource::READ_R, RAMRelatedFunctions::RMR, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r7, r);
  processor.loadableRegisters().loadT(t);
  processor.cycle();
  CHECK(processor.resetModeRegister() == t);
}

TEST_CASE("Processor completes a software boot by starting each task in the bank its bit of the reset mode register selects, the emulator in RAM0 after RMR<- 177776B, and setting the register back to all ones (manual 8.4, 9.2.2; ContrAlto 2 UCodeMemory.LoadBanksFromRMR)") {
  const int                  r7             = 7;
  const int                  sio            = 012;
  const unsigned short       emulatorInRAM0 = 0177776;
  const unsigned short       allOnes        = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r7, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RMR, SpecialFunction2::NONE, KEEP, KEEP), sio));
  memory.store(sio, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(NO_OPERATION, AFTER_BOOTING));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.loadableRegisters().loadR(r7, emulatorInRAM0);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.bank(Task::EMULATOR) == MicroInstructionBank::RAM0);
  CHECK(processor.bank(Task::KSEC) == MicroInstructionBank::ROM0);
  CHECK(processor.resetModeRegister() == allOnes);
  CHECK(processor.onDeckAddress() == EMULATOR_START);
  CHECK(memory.lastRead() == AFTER_BOOTING);
}

TEST_CASE("Processor completes a software boot by resetting the extended memory bank registers to 0 (manual 2.3 EXTENDED MEMORY, 9.2.2; ContrAlto 2 Memory.SoftReset)") {
  const int                  emulatorBank = 0177740;
  const int                  ksecBank     = 0177744;
  const unsigned short       cleared      = 0177760;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(STARTF_FROM_R5, BOOTING));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  mainMemory.write(emulatorBank, 017);
  mainMemory.write(ksecBank, 017);
  processor.cycle();
  processor.cycle();
  CHECK(mainMemory.read(emulatorBank) == cleared);
  CHECK(mainMemory.read(ksecBank) == cleared);
}

TEST_CASE("Processor completes a software boot by resetting the emulator's S register bank to 0, as manual 8.7 says a reset does, where ContrAlto 2 CPU.SoftReset keeps it (manual 8.7, 9.2.2)") {
  const ThreeKRAMConfiguration threeKRAM;
  const int                    r6        = 6;
  const int                    s5        = 5;
  const int                    esrb      = 1;
  const unsigned short         bank7     = 016;
  const unsigned short         bank0Word = 0111111;
  const unsigned short         bank7Word = 0177777;
  MicroInstructionMemoryFake   memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(s5, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), esrb));
  memory.store(esrb, withNext(microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::ESRB, SpecialFunction2::NONE, KEEP, KEEP), BOOTING));
  memory.store(BOOTING, withNext(STARTF_FROM_R5, AFTER_BOOTING));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.loadableRegisters().loadR(r6, bank7);
  processor.loadableRegisters().loadS(0, s5, bank0Word);
  processor.loadableRegisters().loadS(7, s5, bank7Word);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.onDeckAddress() == EMULATOR_START);
  for (int cycle = 0; cycle <= RESET_CYCLES; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == bank0Word);
}

TEST_CASE("Processor completes a software boot by waking the disk sector task, as RESET' sets STSKENA, its wakeup flip-flop 22b (manual 9.2.2: the boot is the hardware reset; schematic as SALTO disk.c gives it), so KSEC initializes itself as soon as the emulator yields (ContrAlto 2 CPU.SoftReset)") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(STARTF_FROM_R5, BOOTING));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.cycle();
  processor.cycle();
  CHECK(processor.priorityEncoder()->hasWakeup(Task::KSEC));
}

TEST_CASE("Processor completes a software boot leaving the disk word task's wakeup as it was, as no reset reaches KWD's wakeup flip-flops 53a and 43a: only WDALLOW, KCOM's WDINHIB, and KWD's BLOCK clear them (schematic as SALTO disk.c gives it); ContrAlto 2 CPU.SoftReset removes it") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(STARTF_FROM_R5, BOOTING));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.priorityEncoder()->assertWakeup(Task::KWD);
  processor.cycle();
  processor.cycle();
  CHECK(processor.priorityEncoder()->hasWakeup(Task::KWD));
}

TEST_CASE("Processor lets the NEXT modification of the microinstruction that completes a software boot modify the NEXT of the emulator's microinstruction at 0, as ContrAlto 2 keeps the task's next modifier through CPU.SoftReset (manual BRANCHING)") {
  const int                  r6       = 6;
  const int                  modified = BOOTING | 1;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::BUS_EQUALS_ZERO, KEEP, KEEP), AFTER_BOOTING));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.cycle();
  processor.cycle();
  CHECK(processor.onDeckAddress() == EMULATOR_START);
  CHECK(processor.mpc(Task::EMULATOR) == modified);
}

TEST_CASE("Processor completes a software boot after the emulator's next microinstruction, not after a microinstruction of another task that runs in between, as ContrAlto 2 keeps the boot in the emulator task (ContrAlto 2 Task._softReset)") {
  const int                  sio       = 012;
  const int                  ksecTask  = 030;
  const int                  ksecAfter = 031;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, sio));
  memory.store(sio, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(NO_OPERATION, AFTER_BOOTING));
  memory.store(KSEC_START, withNext(NO_OPERATION, ksecTask));
  memory.store(ksecTask, withNext(TASK_SWITCH, ksecAfter));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.priorityEncoder()->removeWakeup(Task::KSEC);
  processor.cycle();
  CHECK(processor.onDeckTask() == Task::KSEC);
  CHECK(processor.onDeckAddress() == ksecTask);
  processor.cycle();
  processor.cycle();
  CHECK(processor.onDeckTask() == Task::EMULATOR);
  CHECK(processor.onDeckAddress() == BOOTING);
  processor.cycle();
  CHECK(processor.onDeckAddress() == EMULATOR_START);
  CHECK(processor.mpc(Task::KSEC) == KSEC_START);
}

TEST_CASE("Processor's software boot holds RESET for the 16 cycles in which the reset sequencer writes each task's MPC, running no microinstruction, and the emulator's microinstruction at 0 runs in the cycle after them (218094B CTL3K sh.7: the 82S23 U38 steps CT through the 16 tasks; patent 4103330 col.6: RESET is maintained for 16 cycles; 217113A: the software boot drives the same SRESET' as the boot button); Interim before and ContrAlto 2 CPU.SoftReset ran it in the next cycle") {
  const int                  r6    = 6;
  const int                  r7    = 7;
  const int                  sio   = 012;
  const unsigned short       first = 0111111;
  const unsigned short       last  = 0122222;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), sio));
  memory.store(sio, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(microInstructionWord(r7, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), AFTER_BOOTING));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.loadableRegisters().loadR(r6, first);
  processor.loadableRegisters().loadR(r7, last);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  for (int cycle = 0; cycle < RESET_CYCLES; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == last);
  CHECK(processor.onDeckTask() == Task::EMULATOR);
  CHECK(processor.onDeckAddress() == EMULATOR_START);
  processor.cycle();
  CHECK(processor.registers().l() == first);
  CHECK(processor.onDeckAddress() == sio);
}

TEST_CASE("Processor's software boot ends with the emulator as the current task, as the reset sequencer ends by loading CT with 0, also when the microinstruction that completes the boot TASKs with the disk sector task woken by the reset (218094B CTL3K sh.7: the sequence ends at RDCT=0, loading CT=0 as it sets U27 Q5); Interim before kept that TASK's choice, KSEC; ContrAlto 2 CPU.SoftReset starts in the emulator too") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(TASK_SWITCH, AFTER_BOOTING));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  processor.cycle();
  processor.cycle();
  for (int cycle = 0; cycle <= RESET_CYCLES; cycle++) {
    processor.cycle();
  }
  CHECK(processor.priorityEncoder()->hasWakeup(Task::KSEC));
  CHECK(processor.onDeckTask() == Task::EMULATOR);
  CHECK(processor.onDeckAddress() == BOOTING);
}

TEST_CASE("Processor runs the emulator's F2 17B, which the manual leaves undefined, as ACSOURCE, as the boards decode F2 16B and 17B alike, never looking at F2(3): the dispatch PROM takes A0 from F2(2) and is enabled by F2(0) F2(1) EMACT, not F2 14B, IR(00)' (216642A sheet 13 U3, U10, U35; 218094B sheet 15 u3, u35b), the IR(00) multiplexer by the same gate (u4, u24), and RA3/RA4 by EMACT F2(0) F2(1) F2(2) and IR(01)'/IR(02)' (216381D sheet 6 A59, A60; 218090A sheet 6 u59, u60), where Interim halted: with IR[0] set it ORs 3-IR[8-9] onto NEXT, with IR[0] clear the PROM word at IR[1-7], and it reads the accumulator SrcAC") {
  const int                  r4                  = 4;
  const int                  r6                  = 6;
  const unsigned short       arithmetic          = 0100100;
  const unsigned short       ir                  = 0020400;
  const int                  acsourceOfIR1To7041 = 013;
  const unsigned short       accumulator         = 0123456;
  DispatchMemoryFake         dispatch;
  MicroInstructionMemoryFake memory;
  dispatch.store(0041, acsourceOfIR1To7041);
  memory.store(EMULATOR_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17, KEEP, KEEP), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(r4, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17, KEEP, LOAD), MI_100B));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &dispatch);
  processor.loadableRegisters().loadIR(arithmetic);
  processor.cycle();
  CHECK_FALSE(processor.isHalted());
  CHECK(processor.mpc(Task::EMULATOR) == (MI_100B | 2));
  processor.loadableRegisters().loadIR(ir);
  processor.loadableRegisters().loadR(r6, accumulator);
  processor.cycle();
  CHECK_FALSE(processor.isHalted());
  CHECK(processor.registers().l() == accumulator);
  CHECK(processor.mpc(Task::EMULATOR) == (MI_100B | acsourceOfIR1To7041));
}

TEST_CASE("Processor IR_ loads the emulator's IR from the BUS (manual 3.4)") {
  const int                  r5   = 5;
  const unsigned short       word = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, EmulatorFunctions::LOAD_IR, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, word);
  processor.cycle();
  CHECK(processor.registers().ir() == word);
}

TEST_CASE("Processor BUSODD merges BUS[15] into NEXT[9] of the on-deck microinstruction (manual 3.4)") {
  const int                  r5          = 5;
  const int                  rows        = 2;
  const unsigned short       buses[rows] = {0000001, 0177776};
  const int                  mpcs[rows]  = {MI_101B, MI_100B};
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, EmulatorFunctions::BUSODD, KEEP, KEEP), MI_102B));
    memory.store(MI_102B, withNext(NO_OPERATION, MI_100B));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadR(r5, buses[row]);
    processor.cycle();
    CHECK(processor.mpc(Task::EMULATOR) == mpcs[row]);
  }
}

TEST_CASE("Processor IDISP of an IR with IR[0] set, an arithmetic instruction, ORs onto NEXT of the on-deck microinstruction 3-IR[8-9], the complement of the SH field, through the multiplexer and not the dispatch PROM (manual 3.4)") {
  const int            rows             = 2;
  const unsigned short irs[rows]        = {0100200, 0100000};
  const int            dispatches[rows] = {1, 3};
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, EmulatorFunctions::IDISP, KEEP, KEEP), MI_102B));
    memory.store(MI_102B, withNext(NO_OPERATION, MI_100B));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadIR(irs[row]);
    processor.cycle();
    CHECK(processor.mpc(Task::EMULATOR) == (MI_100B | dispatches[row]));
  }
}

TEST_CASE("Processor ACSOURCE of an IR with IR[0] set, an arithmetic instruction, ORs onto NEXT of the on-deck microinstruction 3-IR[8-9], the complement of the SH field, through the multiplexer and not the dispatch PROM (manual 3.4)") {
  const int            rows             = 2;
  const unsigned short irs[rows]        = {0100100, 0100300};
  const int            dispatches[rows] = {2, 0};
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, EmulatorFunctions::ACSOURCE, KEEP, KEEP), MI_102B));
    memory.store(MI_102B, withNext(NO_OPERATION, MI_100B));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadIR(irs[row]);
    processor.cycle();
    CHECK(processor.mpc(Task::EMULATOR) == (MI_100B | dispatches[row]));
  }
}

TEST_CASE("Processor refuses ACSOURCE and IDISP of an IR with IR[0] clear while it has no dispatch PROM, whence alone their dispatch comes (manual 3.4)") {
  const unsigned short   ir     = 0060400;
  const SpecialFunction2 f2s[2] = {EmulatorFunctions::ACSOURCE, EmulatorFunctions::IDISP};
  for (const SpecialFunction2 f2 : f2s) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, f2, KEEP, KEEP), MI_102B));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadIR(ir);
    CHECK_THROWS_WITH_AS(processor.cycle(), "no dispatch PROM: ACSOURCE and IDISP need ACSOURCE.NEW or ACSOURCE.OLD", std::logic_error);
  }
}

TEST_CASE("Processor built with a dispatch PROM ORs onto NEXT of the on-deck microinstruction what the PROM holds at IR[1-7] for ACSOURCE and at 200B+IR[1-7] for IDISP (manual 3.4)") {
  const unsigned short       ir                  = 0060400;
  const int                  acsourceOfIR1To7141 = 013;
  const int                  idispOfIR1To7141    = 012;
  const SpecialFunction2     f2s[2]              = {EmulatorFunctions::ACSOURCE, EmulatorFunctions::IDISP};
  const int                  dispatches[2]       = {acsourceOfIR1To7141, idispOfIR1To7141};
  DispatchMemoryFake         dispatch;
  dispatch.store(0141, acsourceOfIR1To7141);
  dispatch.store(0341, idispOfIR1To7141);
  for (int row = 0; row < 2; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, f2s[row], KEEP, KEEP), MI_102B));
    memory.store(MI_102B, withNext(NO_OPERATION, MI_100B));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &dispatch);
    processor.loadableRegisters().loadIR(ir);
    processor.cycle();
    CHECK(processor.mpc(Task::EMULATOR) == (MI_100B | dispatches[row]));
  }
}

TEST_CASE("Processor ACSOURCE replaces the two low-order bits of RSELECT with IR[1-2] XOR 3, addressing the accumulator SrcAC in R0-R3, to read and to load R (manual 3.4)") {
  const int                  r5          = 5;
  const int                  r6          = 6;
  const unsigned short       ir          = 0020000;
  const unsigned short       accumulator = 0123456;
  const unsigned short       l           = 0154321;
  DispatchMemoryFake         dispatch;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, EmulatorFunctions::ACSOURCE, KEEP, LOAD), MI_100B));
  memory.store(MI_100B, microInstructionWord(r5, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::NONE, EmulatorFunctions::ACSOURCE, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &dispatch);
  processor.loadableRegisters().loadIR(ir);
  processor.loadableRegisters().loadR(r6, accumulator);
  processor.cycle();
  CHECK(processor.registers().l() == accumulator);
  processor.loadableRegisters().loadL(l);
  processor.cycle();
  CHECK(processor.registers().r(r6) == l);
}

TEST_CASE("Processor ACDEST replaces the two low-order bits of RSELECT with IR[3-4] XOR 3, addressing the accumulator DestAC in R0-R3, to read and to load R (manual 3.4)") {
  const int                  r5          = 5;
  const int                  r6          = 6;
  const unsigned short       ir          = 0004000;
  const unsigned short       accumulator = 0123456;
  const unsigned short       l           = 0154321;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, EmulatorFunctions::ACDEST, KEEP, LOAD), MI_100B));
  memory.store(MI_100B, microInstructionWord(r5, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::NONE, EmulatorFunctions::ACDEST, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadIR(ir);
  processor.loadableRegisters().loadR(r6, accumulator);
  processor.cycle();
  CHECK(processor.registers().l() == accumulator);
  CHECK(processor.onDeckAddress() == MI_100B);
  processor.loadableRegisters().loadL(l);
  processor.cycle();
  CHECK(processor.registers().r(r6) == l);
}

static unsigned short arithmeticInstruction(int destAC, int aFunc, int carry, bool noLoad, int skip) {
  return Word16::fromInt(0100000 | destAC << 11 | aFunc << 8 | carry << 4 | Word16::bitOf(noLoad) << 3 | skip);
}

TEST_CASE("Processor MAGIC loads R with L shifted by the F1 and filled from the T the microinstruction begins with: R MRSH 1 brings T[15] into bit 0, while T is loaded (manual 3.4)") {
  const int                  r5      = 5;
  const unsigned short       l       = 0000002;
  const unsigned short       t       = 0000001;
  const unsigned short       shifted = 0100001;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::L_RSH_1, EmulatorFunctions::MAGIC, LOAD, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadL(l);
  processor.loadableRegisters().loadT(t);
  processor.cycle();
  CHECK(processor.registers().r(r5) == shifted);
  CHECK(processor.registers().t() == 0);
}

TEST_CASE("Processor MAGIC loads no R without BS LOAD_R (manual 3.4)") {
  const int                  r5   = 5;
  const unsigned short       word = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::L_LSH_1, EmulatorFunctions::MAGIC, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, word);
  processor.loadableRegisters().loadT(0177777);
  processor.cycle();
  CHECK(processor.registers().r(r5) == word);
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor DNS_ stores the shifter output into the accumulator DestAC, addressed by IR[3-4] XOR 3, unless IR[12] (NL) is set, even with BS LOAD_R (manual 3.4)") {
  const int                  r5          = 5;
  const int                  r6          = 6;
  const int                  ac1         = 1;
  const int                  mov         = 2;
  const int                  none        = 0;
  const unsigned short       accumulator = 0123456;
  const unsigned short       l           = 0154321;
  const bool                 noLoads[2]  = {false, true};
  for (const bool noLoad : noLoads) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::NONE, EmulatorFunctions::LOAD_DNS, KEEP, KEEP), MI_100B));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadIR(arithmeticInstruction(ac1, mov, none, noLoad, none));
    processor.loadableRegisters().loadR(r6, accumulator);
    processor.loadableRegisters().loadL(l);
    processor.cycle();
    CHECK(processor.registers().r(r6) == (noLoad ? accumulator : l));
    CHECK(processor.onDeckAddress() == MI_100B);
  }
}

TEST_CASE("Processor DNS_ loads CARRY from the carry of the instruction in IR: CY none keeps CARRY, Z clears, O sets, C complements, and every function, COM, MOV and AND too, complements it again when the latched ALUC0 is set, as the 7486 XOR with LALUC0 has no IR[5-7] term (Alto I ALU p.4, pdf 21), where Interim 28da092c and ContrAlto 2 skipped it for COM, MOV and AND") {
  const int  rows            = 12;
  const int  aFuncs[rows]    = {2, 2, 2, 2, 2, 0, 7, 1, 3, 4, 5, 6};
  const int  carries[rows]   = {0, 1, 2, 3, 3, 0, 0, 0, 0, 0, 0, 2};
  const bool aluc0s[rows]    = {true, true, false, false, true, true, true, true, true, true, true, true};
  const bool expected[rows]  = {false, true, true, false, true, false, false, false, false, false, false, false};
  const int  ac0             = 0;
  const int  none            = 0;
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::NONE, EmulatorFunctions::LOAD_DNS, KEEP, KEEP));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadIR(arithmeticInstruction(ac0, aFuncs[row], carries[row], false, none));
    processor.loadableRegisters().loadCARRY(true);
    processor.loadableRegisters().loadALUC0(aluc0s[row]);
    processor.cycle();
    CHECK(processor.registers().carry() == expected[row]);
  }
}

TEST_CASE("Processor DNS_ rotates L through the carry and stores the carry out into CARRY; with IR[12] (NL) set CARRY does not change (manual 3.1, 3.4)") {
  const int            r3      = 3;
  const int            ac0     = 0;
  const int            mov     = 2;
  const int            one     = 2;
  const int            none    = 0;
  const unsigned short l       = 0100002;
  const unsigned short rotated = 0000005;
  const bool           noLoads[2] = {false, true};
  for (const bool noLoad : noLoads) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::L_LSH_1, EmulatorFunctions::LOAD_DNS, KEEP, KEEP));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadIR(arithmeticInstruction(ac0, mov, one, noLoad, none));
    processor.loadableRegisters().loadL(l);
    processor.cycle();
    CHECK(processor.registers().r(r3) == (noLoad ? 0 : rotated));
    CHECK(processor.registers().carry() == !noLoad);
  }
}

TEST_CASE("Processor DNS_ sets SKIP from the skip field IR[13-15] of the result and its carry, also with IR[12] (NL) set: never, SKP, SZC, SNC, SZR, SNR, SEZ, SBN (manual 3.1, 3.4)") {
  const int            skips              = 8;
  const int            combinations       = 4;
  const unsigned short ls[combinations]   = {0, 0, 0100, 0100};
  const int            cys[combinations]  = {1, 2, 1, 2};
  const bool           expected[skips][combinations] = {
    {false, false, false, false},
    {true,  true,  true,  true },
    {true,  false, true,  false},
    {false, true,  false, true },
    {true,  true,  false, false},
    {false, false, true,  true },
    {true,  true,  true,  false},
    {false, false, false, true }
  };
  const int            ac0                = 0;
  const int            mov                = 2;
  const bool           noLoads[2]         = {false, true};
  for (const bool noLoad : noLoads) {
    for (int skip = 0; skip < skips; skip++) {
      for (int combination = 0; combination < combinations; combination++) {
        MicroInstructionMemoryFake memory;
        memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::LOAD_R, SpecialFunction1::NONE, EmulatorFunctions::LOAD_DNS, KEEP, KEEP));
        XMMainMemory               mainMemory(&NO_DEVICES);
        Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
        processor.loadableRegisters().loadIR(arithmeticInstruction(ac0, mov, cys[combination], noLoad, skip));
        processor.loadableRegisters().loadL(ls[combination]);
        processor.loadableRegisters().loadSKIP(!expected[skip][combination]);
        processor.cycle();
        CHECK(processor.registers().skip() == expected[skip][combination]);
      }
    }
  }
}

TEST_CASE("Processor IR_ clears the emulator's SKIP flip flop (manual 3.4)") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, EmulatorFunctions::LOAD_IR, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadSKIP(true);
  processor.cycle();
  CHECK_FALSE(processor.registers().skip());
}

TEST_CASE("Processor IR_ merges BUS[0] and BUS[5-7] into NEXT[6-9] of the on-deck microinstruction, a first level instruction dispatch (manual 3.4)") {
  const int                  r5          = 5;
  const int                  rows        = 3;
  const unsigned short       buses[rows] = {0102400, 0003400, 0074377};
  const int                  mpcs[rows]  = {0115, 0107, 0100};
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, EmulatorFunctions::LOAD_IR, KEEP, KEEP), MI_101B));
    memory.store(MI_101B, withNext(NO_OPERATION, MI_100B));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadR(r5, buses[row]);
    processor.cycle();
    CHECK(processor.mpc(Task::EMULATOR) == mpcs[row]);
  }
}

TEST_CASE("Processor _DISP puts IR[8-15] on BUS[8-15] and zeros BUS[0-7] when IR[6-7]=0, a page 0 address (manual 3.4)") {
  const unsigned short       ir       = 0020377;
  const unsigned short       pageZero = 0000377;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_DISP, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadIR(ir);
  processor.cycle();
  CHECK(processor.registers().l() == pageZero);
}

TEST_CASE("Processor _DISP sign-extends IR[8-15] onto the BUS when IR[6-7] is not 0, a relative address (manual 3.4)") {
  const int                  rows                = 4;
  const unsigned short       irs[rows]           = {0000600, 0001200, 0001777, 0000577};
  const unsigned short       displacements[rows] = {0177600, 0177600, 0177777, 0000177};
  for (int row = 0; row < rows; row++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_DISP, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
    XMMainMemory               mainMemory(&NO_DEVICES);
    Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadIR(irs[row]);
    processor.cycle();
    CHECK(processor.registers().l() == displacements[row]);
  }
}

TEST_CASE("Processor executes first the emulator task's microinstruction at MPC 0, the emulator's task number") {
  const unsigned short       allOnes = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  CHECK(processor.registers().l() == allOnes);
}

TEST_CASE("Processor executes next the microinstruction at the NEXT of the one before") {
  const int                  next    = 0100;
  const unsigned short       zero    = 0;
  const unsigned short       allOnes = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(NO_OPERATION, next));
  memory.store(next, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  CHECK(processor.registers().l() == zero);
  processor.cycle();
  CHECK(processor.registers().l() == allOnes);
}

TEST_CASE("Processor shows the task and address of the on-deck microinstruction, the next one it executes (manual BRANCHING)") {
  const int                  onDeck = 0100;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(NO_OPERATION, onDeck));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  CHECK(processor.onDeckTask() == Task::EMULATOR);
  CHECK(processor.onDeckAddress() == EMULATOR_START);
  processor.cycle();
  CHECK(processor.onDeckTask() == Task::EMULATOR);
  CHECK(processor.onDeckAddress() == onDeck);
}

TEST_CASE("Processor stores in the MPC, at the end of the cycle, the NEXT of the on-deck microinstruction it fetched") {
  const int                  onDeck     = 0100;
  const int                  afterwards = 0200;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(NO_OPERATION, onDeck));
  memory.store(onDeck, withNext(NO_OPERATION, afterwards));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  CHECK(processor.mpc(Task::EMULATOR) == afterwards);
}

TEST_CASE("Processor starts every task other than the emulator at the location which is its task number (manual INITIALIZATION)") {
  MicroInstructionMemoryFake memory;
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  for (int task = (int) Task::EMULATOR + 1; task < TASK_COUNT; task++) {
    CHECK(processor.mpc((Task) task) == task);
  }
}

TEST_CASE("Processor SH<0 modifies the NEXT of the on-deck microinstruction: 100B, 101B, 103B when L<0 (manual BRANCHING)") {
  const unsigned short       negative = 0100000;
  const unsigned short       allOnes  = 0177777;
  MicroInstructionMemoryFake memory;
  storeManualBranchingExample(memory, SpecialFunction2::SH_LESS_THAN_ZERO);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadL(negative);
  processor.cycle();
  processor.cycle();
  CHECK(processor.mpc(Task::EMULATOR) == MI_103B);
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == allOnes);
}

TEST_CASE("Processor SH<0 leaves the NEXT of the on-deck microinstruction: 100B, 101B, 102B when L>0 (manual BRANCHING)") {
  const unsigned short       positive = 0077777;
  const unsigned short       zero     = 0;
  MicroInstructionMemoryFake memory;
  storeManualBranchingExample(memory, SpecialFunction2::SH_LESS_THAN_ZERO);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadL(positive);
  processor.cycle();
  processor.cycle();
  CHECK(processor.mpc(Task::EMULATOR) == MI_102B);
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == zero);
}

TEST_CASE("Processor ALUCY ORs ALUC0, the carry of the most recent microinstruction that loaded L, onto the on-deck NEXT") {
  MicroInstructionMemoryFake memory;
  storeManualBranchingExample(memory, SpecialFunction2::ALUCY);
  memory.store(EMULATOR_START, withNext(microInstructionWord(R0, ALUFunction::BUS_PLUS_1, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_100B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  processor.cycle();
  CHECK(processor.mpc(Task::EMULATOR) == MI_103B);
}

TEST_CASE("Processor ALUCY ORs the ALUC0 the microinstruction begins with, not the carry it produces itself while loading L") {
  MicroInstructionMemoryFake memory;
  storeManualBranchingExample(memory, SpecialFunction2::ALUCY);
  memory.store(MI_100B, withNext(microInstructionWord(R0, ALUFunction::BUS_PLUS_1, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::ALUCY, KEEP, LOAD), MI_101B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  processor.cycle();
  CHECK(processor.mpc(Task::EMULATOR) == MI_102B);
}

TEST_CASE("Processor keeps ALUC0 through a microinstruction that does not load L") {
  const int                  between = 050;
  MicroInstructionMemoryFake memory;
  storeManualBranchingExample(memory, SpecialFunction2::ALUCY);
  memory.store(EMULATOR_START, withNext(microInstructionWord(R0, ALUFunction::BUS_PLUS_1, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), between));
  memory.store(between, withNext(microInstructionWord(R0, ALUFunction::BUS_PLUS_1, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.mpc(Task::EMULATOR) == MI_103B);
}

TEST_CASE("Processor BUS ORs BUS[6-15] of the microinstruction's BUS onto the on-deck NEXT") {
  const int                  r5         = 5;
  const unsigned short       bus        = 0100003;
  const int                  onDeck     = 0100;
  const int                  onDeckNext = 0200;
  const int                  modified   = 0203;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::BUS, KEEP, KEEP), onDeck));
  memory.store(onDeck, withNext(NO_OPERATION, onDeckNext));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, bus);
  processor.cycle();
  CHECK(processor.mpc(Task::EMULATOR) == modified);
}

TEST_CASE("Processor TASK loads the current task register, at the end of the microinstruction, with the task requesting a wakeup") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, TASK_SWITCH);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  CHECK(processor.currentTask() == Task::EMULATOR);
  processor.cycle();
  CHECK(processor.currentTask() == Task::KSEC);
}

TEST_CASE("Processor TASK switches to the highest-priority task requesting a wakeup, the one with the highest number") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, TASK_SWITCH);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.priorityEncoder()->assertWakeup(Task::DWT);
  processor.priorityEncoder()->assertWakeup(Task::MRT);
  processor.cycle();
  CHECK(processor.currentTask() == Task::DWT);
}

TEST_CASE("Processor TASK keeps the emulator when no other task requests a wakeup, as the emulator always does") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, TASK_SWITCH);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  CHECK(processor.currentTask() == Task::EMULATOR);
}

TEST_CASE("Processor keeps the current task without TASK, even when a higher-priority task requests a wakeup") {
  MicroInstructionMemoryFake memory;
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  CHECK(processor.currentTask() == Task::EMULATOR);
}

TEST_CASE("Processor TASK goes to a lower-priority task once the higher one removes its wakeup") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, TASK_SWITCH);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.priorityEncoder()->assertWakeup(Task::DWT);
  processor.priorityEncoder()->removeWakeup(Task::DWT);
  processor.cycle();
  CHECK(processor.currentTask() == Task::KSEC);
}

TEST_CASE("Processor refuses to remove the emulator's wakeup: the emulator is always requesting wakeup") {
  MicroInstructionMemoryFake memory;
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  CHECK_THROWS_AS(processor.priorityEncoder()->removeWakeup(Task::EMULATOR), std::logic_error);
}

TEST_CASE("Processor runs one more microinstruction of the old task after TASK, as the manual's A-F and J-M table shows") {
  const int                  a               = EMULATOR_START;
  const int                  b               = 010;
  const int                  c               = 011;
  const int                  d               = 012;
  const int                  e               = 013;
  const int                  f               = 014;
  const int                  g               = 015;
  const int                  j               = KSEC_START;
  const int                  k               = 020;
  const int                  l               = 021;
  const int                  m               = 022;
  const int                  rows            = 8;
  const int                  executing[rows] = {a, b, c, d, j, k, l, e};
  const int                  fetching[rows]  = {b, c, d, j, k, l, e, f};
  const Task                 mpcTask[rows]   = {Task::EMULATOR, Task::EMULATOR, Task::EMULATOR, Task::KSEC, Task::KSEC, Task::KSEC, Task::EMULATOR, Task::EMULATOR};
  const int                  mpc[rows]       = {c, d, e, k, l, m, f, g};
  const int                  jRow            = 4;
  MicroInstructionMemoryFake memory;
  memory.store(a, withNext(NO_OPERATION, b));
  memory.store(b, withNext(NO_OPERATION, c));
  memory.store(c, withNext(TASK_SWITCH, d));
  memory.store(d, withNext(NO_OPERATION, e));
  memory.store(e, withNext(NO_OPERATION, f));
  memory.store(f, withNext(NO_OPERATION, g));
  memory.store(j, withNext(NO_OPERATION, k));
  memory.store(k, withNext(TASK_SWITCH, l));
  memory.store(l, withNext(NO_OPERATION, m));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  for (int row = 0; row < rows; row++) {
    CHECK(memory.lastRead() == executing[row]);
    processor.cycle();
    CHECK(memory.lastRead() == fetching[row]);
    CHECK(processor.mpc(mpcTask[row]) == mpc[row]);
    if (row == jRow) {
      processor.priorityEncoder()->removeWakeup(Task::KSEC);
    }
  }
}

TEST_CASE("Processor ORs onto the on-deck NEXT the NEXT modifier a task-specific F1 answers together with the F2's, as OrbitStatus sets NEXT[7] (Orbit guide 1.9)") {
  const int                  d          = 010;
  const int                  e          = 012;
  const int                  onDeck     = 0100;
  const int                  onDeckNext = 0200;
  const int                  next7      = 4;
  const int                  modified   = 0205;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, d));
  memory.store(d, withNext(NO_OPERATION, e));
  memory.store(ORBIT_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::TASK_SPECIFIC_17, SpecialFunction2::BUS_EQUALS_ZERO, KEEP, KEEP), onDeck));
  memory.store(onDeck, withNext(NO_OPERATION, onDeckNext));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  functions.answerF1(next7);
  processor.connect(Task::ORBIT, &functions);
  processor.priorityEncoder()->assertWakeup(Task::ORBIT);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(functions.f1() == SpecialFunction1::TASK_SPECIFIC_17);
  CHECK(processor.mpc(Task::ORBIT) == modified);
}

TEST_CASE("Processor lets a NEXT modification in the microinstruction after TASK affect the new task, as the manual warns") {
  const int                  c        = EMULATOR_START;
  const int                  d        = 010;
  const int                  e        = 012;
  const int                  j        = KSEC_START;
  const int                  k        = 020;
  const int                  modified = 021;
  MicroInstructionMemoryFake memory;
  memory.store(c, withNext(TASK_SWITCH, d));
  memory.store(d, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::BUS_EQUALS_ZERO, KEEP, KEEP), e));
  memory.store(j, withNext(NO_OPERATION, k));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  CHECK(processor.mpc(Task::KSEC) == modified);
  CHECK(processor.mpc(Task::EMULATOR) == e);
}

TEST_CASE("Processor loads M with L in the emulator task, the only RAM-related task of the standard Alto (manual 8.1, 8.7)") {
  const unsigned short       allOnes = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.cycle();
  CHECK(processor.registers().m() == allOnes);
}

TEST_CASE("Processor keeps M when a task that is not RAM-related loads L") {
  const int                  d       = 010;
  const unsigned short       zero    = 0;
  const unsigned short       allOnes = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, d));
  memory.store(KSEC_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == allOnes);
  CHECK(processor.registers().m() == zero);
}

TEST_CASE("Processor runs the microinstruction after TASK as the old task: it loads M as the emulator") {
  const int                  d       = 010;
  const unsigned short       allOnes = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, d));
  memory.store(d, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  CHECK(processor.currentTask() == Task::KSEC);
  CHECK(processor.registers().m() == allOnes);
}

TEST_CASE("Processor BUS+SKIP adds the emulator's SKIP flip flop to the BUS (manual 3.4)") {
  const int                  r5       = 5;
  const unsigned short       r           = 0x1234;
  const unsigned short       incremented = 0x1235;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS_PLUS_SKIP, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, r);
  processor.loadableRegisters().loadSKIP(true);
  processor.cycle();
  CHECK(processor.registers().l() == incremented);
}

TEST_CASE("Processor honours TASK in the first microinstruction of a task after a switch, as CURT's XPREG_ CURX, TASK; CSR_ CURDATA, :CURT expects (manual 2.4: only two consecutive TASKs are illegal)") {
  const int                  d = 010;
  const int                  k = 020;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, d));
  memory.store(KSEC_START, withNext(TASK_SWITCH, k));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.priorityEncoder()->assertWakeup(Task::DWT);
  processor.cycle();
  CHECK(processor.currentTask() == Task::DWT);
}

static void runFirstKSECInstruction(Processor& processor) {
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.cycle();
}

TEST_CASE("Processor puts on the BUS the task-specific BS 3 of the running task's functions (manual 2.1, appendix A)") {
  const unsigned short       kstat = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(KSEC_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::TASK_SPECIFIC_3, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(kstat);
  processor.connect(Task::KSEC, &functions);
  runFirstKSECInstruction(processor);
  CHECK(processor.registers().l() == kstat);
}

TEST_CASE("Processor ANDs the constant ROM word addressed by RSELECT.BS onto a task-specific BS 4 too: ContrAlto 2 gates constants for BS>=4, as the manual's 'four bus sources >4' counts (BS 4 to 7)") {
  const int                  r1      = 1;
  const int                  r1BS4   = 014;
  const unsigned short       kdata   = 0123456;
  const unsigned short       mask    = 07;
  const unsigned short       masked  = 06;
  MicroInstructionMemoryFake memory;
  ConstantMemoryFake         constants;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(KSEC_START, microInstructionWord(r1, ALUFunction::BUS, BusSource::TASK_SPECIFIC_4, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  constants.store(r1BS4, mask);
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(kdata);
  processor.connect(Task::KSEC, &functions);
  runFirstKSECInstruction(processor);
  CHECK(processor.registers().l() == masked);
}

TEST_CASE("Processor gives a task-specific F1 and the BUS to the running task's functions (manual 2.1, appendix A)") {
  const int                  r5    = 5;
  const unsigned short       word  = 0123456;
  const SpecialFunction1     kdata = SpecialFunction1::TASK_SPECIFIC_17;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(KSEC_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, kdata, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.loadableRegisters().loadR(r5, word);
  runFirstKSECInstruction(processor);
  CHECK(functions.f1()    == kdata);
  CHECK(functions.f1Bus() == word);
}

TEST_CASE("Processor ANDs the running task's busAND onto the BUS for every instruction, not only a task-specific F1: the Trident's STATUS is F2 10B and ANDs its status before the ALU (TriConBody.mu STATUS, nSTATUS 'for Bus ANDing'; manual 2.1)") {
  const int                  r5     = 5;
  const unsigned short       word   = 0123456;
  const unsigned short       status = 0070707;
  const SpecialFunction2     f2     = SpecialFunction2::TASK_SPECIFIC_10;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(KSEC_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, f2, KEEP, LOAD));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  functions.andOntoTheBus(status);
  processor.connect(Task::KSEC, &functions);
  processor.loadableRegisters().loadR(r5, word);
  runFirstKSECInstruction(processor);
  CHECK(processor.registers().l() == (word & status));
}

TEST_CASE("Processor signals BLOCK to the running task's functions: its device removes the wakeup (manual 2.4)") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(KSEC_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::BLOCK, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  runFirstKSECInstruction(processor);
  CHECK(functions.blocks() == 1);
}

TEST_CASE("Processor built as an Alto I signals BLOCK to the memory refresh task's functions on MAR_ R37, which clears the MRT request on the Alto I; the Alto II XM needs a BLOCK") {
  const int                  mrtStart = 010;
  const int                  r37      = 037;
  const int                  cycles   = 3;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(mrtStart, microInstructionWord(r37, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP));
  AltoIMainMemory          mainMemory(&NO_DEVICES);
  const AltoISystemType    altoI;
  Processor                altoIIXM(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &altoI, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy altoIIXMFunctions(0);
  TaskSpecificFunctionsSpy functions(0);
  altoIIXM.connect(Task::MRT, &altoIIXMFunctions);
  processor.connect(Task::MRT, &functions);
  altoIIXM.priorityEncoder()->assertWakeup(Task::MRT);
  processor.priorityEncoder()->assertWakeup(Task::MRT);
  for (int cycle = 0; cycle < cycles; cycle++) {
    altoIIXM.cycle();
    processor.cycle();
  }
  CHECK(altoIIXMFunctions.blocks() == 0);
  CHECK(functions.blocks() == 1);
}

TEST_CASE("Processor built as an Alto I clears the memory refresh task's request on MAR_ R37 in any task, as the MEM INT's WAKEMRT 74279 #68 is reset by NAND(MISYSCLK, MAR_, SELR37) and SELR37 is the AND of the MIR's RSEL lines, not gated by the task (Alto I MEM INT p.1, control p.7 #32): the emulator's MAR_ R37 signals BLOCK to MRT's functions and the emulator runs on, where Interim 28da092c and ContrAlto 2 cleared it only for MAR_ R37 in MRT") {
  const int                  r37    = 037;
  const int                  cycles = 2;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r37, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  AltoIMainMemory          mainMemory(&NO_DEVICES);
  const AltoISystemType    altoI;
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &altoI, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::MRT, &functions);
  for (int cycle = 0; cycle < cycles; cycle++) {
    processor.cycle();
  }
  CHECK(functions.blocks() == 1);
  CHECK_FALSE(processor.isHalted());
  CHECK(processor.mpc(Task::EMULATOR) == MI_100B);
}

TEST_CASE("Processor runs BLOCK in the emulator task as no function, as BLOCK' is decoded for every task and only the device boards gate it with their own task, while the emulator's request is wired on: L is loaded and the emulator keeps running (manual 2.1 'not done by the microprocessor', 2.4; 218094B sheet 13 U19, sheet 7 U2 A0 = GND), where Interim halted and ContrAlto 2 blocks the emulator") {
  const int                  r5   = 5;
  const unsigned short       word = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::BLOCK, SpecialFunction2::NONE, KEEP, LOAD), MI_100B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, word);
  processor.cycle();
  CHECK_FALSE(processor.isHalted());
  CHECK(processor.registers().l() == word);
  CHECK(processor.priorityEncoder()->hasWakeup(Task::EMULATOR));
  CHECK(processor.onDeckAddress() == MI_100B);
}

TEST_CASE("Processor runs BLOCK, the task-specific F1s and F2s of a task no board serves as no function, and its task-specific bus sources leave the BUS undriven, all ones, as nothing decodes them (manual 2.1 BS 'nothing (i.e., -1)', 2.4; 218094B sheet 13), where Interim halted: KSEC with no disk controller loads L with 177777B and goes on to NEXT") {
  const unsigned short   allOnes         = 0177777;
  const BusSource        busSources[2]   = {BusSource::TASK_SPECIFIC_3, BusSource::TASK_SPECIFIC_4};
  const SpecialFunction1 f1s[9]          = {SpecialFunction1::BLOCK, SpecialFunction1::TASK_SPECIFIC_10, SpecialFunction1::TASK_SPECIFIC_11, SpecialFunction1::TASK_SPECIFIC_12, SpecialFunction1::TASK_SPECIFIC_13, SpecialFunction1::TASK_SPECIFIC_14, SpecialFunction1::TASK_SPECIFIC_15, SpecialFunction1::TASK_SPECIFIC_16, SpecialFunction1::TASK_SPECIFIC_17};
  const SpecialFunction2 f2s[8]          = {SpecialFunction2::TASK_SPECIFIC_10, SpecialFunction2::TASK_SPECIFIC_11, SpecialFunction2::TASK_SPECIFIC_12, SpecialFunction2::TASK_SPECIFIC_13, SpecialFunction2::TASK_SPECIFIC_14, SpecialFunction2::TASK_SPECIFIC_15, SpecialFunction2::TASK_SPECIFIC_16, SpecialFunction2::TASK_SPECIFIC_17};
  for (const BusSource bs : busSources) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
    memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS, bs, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
    XMMainMemory mainMemory(&NO_DEVICES);
    Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    runFirstKSECInstruction(processor);
    CHECK_FALSE(processor.isHalted());
    CHECK(processor.registers().l() == allOnes);
    CHECK(processor.onDeckAddress() == MI_101B);
  }
  for (const SpecialFunction1 f1 : f1s) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
    memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, f1, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
    XMMainMemory mainMemory(&NO_DEVICES);
    Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    runFirstKSECInstruction(processor);
    CHECK_FALSE(processor.isHalted());
    CHECK(processor.registers().l() == allOnes);
    CHECK(processor.onDeckAddress() == MI_101B);
  }
  for (const SpecialFunction2 f2 : f2s) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
    memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, f2, KEEP, LOAD), MI_101B));
    XMMainMemory mainMemory(&NO_DEVICES);
    Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    runFirstKSECInstruction(processor);
    CHECK_FALSE(processor.isHalted());
    CHECK(processor.registers().l() == allOnes);
    CHECK(processor.onDeckAddress() == MI_101B);
  }
}

TEST_CASE("Processor tells, when it refuses a microinstruction, the task in octal and by name, the mpc of the microinstruction in octal and the refused field") {
  const int                  mi1061B = 01061;
  RefusingFunctionsFake      refusing;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(NO_OPERATION, mi1061B));
  memory.store(mi1061B, microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17, KEEP, KEEP));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.connect(Task::EMULATOR, &refusing);
  processor.cycle();
  processor.cycle();
  CHECK(processor.haltReason() == "task 0 (emulator) mpc 1061: F2 17 not emulated yet");
}

TEST_CASE("Processor halts at a microinstruction it refuses, instead of throwing: it keeps why, and cycles no more, its mpc and registers left as they were") {
  const int                  mi1061B = 01061;
  const unsigned short       zero    = 0;
  RefusingFunctionsFake      refusing;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(NO_OPERATION, mi1061B));
  memory.store(mi1061B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17, KEEP, LOAD), MI_100B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.connect(Task::EMULATOR, &refusing);
  processor.cycle();
  CHECK(!processor.isHalted());
  CHECK(processor.haltReason() == "");
  processor.cycle();
  CHECK(processor.isHalted());
  CHECK(processor.haltReason() != "");
  processor.cycle();
  CHECK(processor.onDeckAddress() == mi1061B);
  CHECK(processor.registers().l() == zero);
}

TEST_CASE("Processor runs a microinstruction whose ALUF is 16B or 17B, loading L and T with the BUS, as the ALU control PROM u10 holds F = BUS there (218090A sheet 9 u10 CE' = GND; alu.a10), where Interim halted and ContrAlto 2 throws") {
  const int            r5           = 5;
  const unsigned short word         = 0123456;
  const ALUFunction    functions[2] = {ALUFunction::UNDEFINED_16, ALUFunction::UNDEFINED_17};
  for (const ALUFunction aluf : functions) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(r5, aluf, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, LOAD), MI_100B));
    XMMainMemory mainMemory(&NO_DEVICES);
    Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadR(r5, word);
    processor.cycle();
    CHECK_FALSE(processor.isHalted());
    CHECK(processor.registers().l() == word);
    CHECK(processor.registers().t() == word);
    CHECK_FALSE(processor.registers().aluc0());
    CHECK(processor.onDeckAddress() == MI_100B);
  }
}

TEST_CASE("Processor _SLOCATION puts on the BUS the S register addressed by RSELECT, in the emulator (manual 8.4)") {
  const int                  r5   = 5;
  const unsigned short       word = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadS(0, r5, word);
  processor.cycle();
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor _SLOCATION with RSELECT 0 puts M on the BUS instead of S register 0, the LREG of the microcode (manual 8.4)") {
  const unsigned short       m    = 0123456;
  const unsigned short       word = 0154321;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(R0, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadM(m);
  processor.loadableRegisters().loadS(0, R0, word);
  processor.cycle();
  CHECK(processor.registers().t() == m);
}

TEST_CASE("Processor SLOCATION_ loads the S register addressed by RSELECT with the M the microinstruction begins with, leaving the BUS undefined, all ones as ContrAlto 2 defines it (manual 8.4)") {
  const int                  r5      = 5;
  const unsigned short       m       = 0123456;
  const unsigned short       allOnes = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, EmulatorFunctions::LOAD_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadM(m);
  processor.cycle();
  CHECK(processor.registers().s(0, r5) == m);
  CHECK(processor.registers().l() == allOnes);
  CHECK(processor.registers().m() == allOnes);
  CHECK(processor.registers().r(r5) == 0);
}

static const int TRIDENT_OUTPUT_START = 3;

static void runFirstTridentOutputInstruction(Processor& processor) {
  processor.priorityEncoder()->assertWakeup(Task::TRIDENT_OUTPUT);
  processor.cycle();
  processor.cycle();
  processor.cycle();
}

TEST_CASE("Processor connects a task RAM-related, as the backpanel wiring change of manual 8.1 makes the Trident's task 3: its L<- loads M too, its _SLOCATION reads the S registers, M for RSELECT 0, and its SLOCATION_ loads them from M (manual 8.1, 8.7; TriConBody.mu KTAG<- M)") {
  const int                  s5   = 5;
  const unsigned short       word = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(TRIDENT_OUTPUT_START, withNext(microInstructionWord(s5, ALUFunction::BUS, SRegisterFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(s5 + 1, ALUFunction::BUS, SRegisterFunctions::LOAD_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, KEEP), MI_100B + 1));
  memory.store(MI_100B + 1, microInstructionWord(R0, ALUFunction::BUS, SRegisterFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connectRAMRelated(Task::TRIDENT_OUTPUT, &functions);
  processor.loadableRegisters().loadS(0, s5, word);
  runFirstTridentOutputInstruction(processor);
  CHECK(processor.registers().l() == word);
  CHECK(processor.registers().m() == word);
  processor.cycle();
  CHECK(processor.registers().s(0, s5 + 1) == word);
  processor.cycle();
  CHECK(processor.registers().t() == word);
  CHECK(processor.taskSpecificFunctions(Task::TRIDENT_OUTPUT) == &functions);
}

TEST_CASE("Processor leaves a task connected the usual way out of the RAM board, as on a standard Alto only the emulator is RAM-related: its L<- leaves M alone and its BS 3 goes to its own functions (manual 8.1)") {
  const unsigned short       m      = 0154321;
  const unsigned short       source = 0123456;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(TRIDENT_OUTPUT_START, microInstructionWord(R0, ALUFunction::BUS, BusSource::TASK_SPECIFIC_3, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(source);
  processor.connect(Task::TRIDENT_OUTPUT, &functions);
  processor.loadableRegisters().loadM(m);
  runFirstTridentOutputInstruction(processor);
  CHECK(processor.registers().l() == source);
  CHECK(processor.registers().m() == m);
}

TEST_CASE("Processor in the 3K RAM configuration keeps a RAM-related task on its own S register bank, 0 after a reset, while the emulator's ESRB<- moves the emulator to bank 7 (manual 8.7 'Each RAM-related task has associated with it a 3-bit register bank number')") {
  const int                  r5        = 5;
  const int                  s5        = 5;
  const unsigned short       bank7     = 016;
  const unsigned short       bank0Word = 0111111;
  const unsigned short       bank7Word = 0177777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::ESRB, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(TASK_SWITCH, MI_100B + 1));
  memory.store(TRIDENT_OUTPUT_START, microInstructionWord(s5, ALUFunction::BUS, SRegisterFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  const ThreeKRAMConfiguration threeKRAM;
  XMMainMemory                 mainMemory(&NO_DEVICES);
  Processor                    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy     functions(0);
  processor.connectRAMRelated(Task::TRIDENT_OUTPUT, &functions);
  processor.loadableRegisters().loadR(r5, bank7);
  processor.loadableRegisters().loadS(0, s5, bank0Word);
  processor.loadableRegisters().loadS(7, s5, bank7Word);
  processor.cycle();
  runFirstTridentOutputInstruction(processor);
  CHECK(processor.currentTask() == Task::TRIDENT_OUTPUT);
  CHECK(processor.registers().l() == bank0Word);
}

TEST_CASE("Processor gives the RAM-related F1s of a RAM-related task to the RAM board, not to the task's functions: RMR<- loads the reset mode register, as F1 13B performs RMR<- in all RAM-related tasks without the 3K RAM (manual 8.4, 8.7)") {
  const int                  r5  = 5;
  const unsigned short       rmr = 0177767;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(TRIDENT_OUTPUT_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RMR, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connectRAMRelated(Task::TRIDENT_OUTPUT, &functions);
  processor.loadableRegisters().loadR(r5, rmr);
  runFirstTridentOutputInstruction(processor);
  CHECK(processor.resetModeRegister() == rmr);
  CHECK(functions.f1() == SpecialFunction1::NONE);
}

TEST_CASE("Processor tells a task's functions when the processor switches to the task, in the cycle that fetches its first microinstruction, as ContrAlto 2's OnTaskSwitch (SECLATE needs it)") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  CHECK(functions.switches() == 0);
  processor.cycle();
  CHECK(functions.switches() == 1);
  processor.cycle();
  CHECK(functions.switches() == 1);
}

TEST_CASE("Processor answers the functions connected to a task, so that a host can decorate them and connect the decorator in their place") {
  MicroInstructionMemoryFake memory;
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy   functions(0);
  processor.connect(Task::KSEC, &functions);
  CHECK(processor.taskSpecificFunctions(Task::KSEC) == &functions);
}

TEST_CASE("Processor tells the executing task's functions every cycle it executes, or tries to execute, one of their microinstructions, also while memory suspends it, as ContrAlto 2's Ethernet task clears its countdown wakeup") {
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_101B));
  memory.store(MI_101B, microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  CHECK(functions.executions() == 0);
  processor.cycle();
  CHECK(functions.executions() == 1);
  processor.cycle();
  processor.cycle();
  CHECK(functions.executions() == 3);
  CHECK(processor.onDeckAddress() == MI_101B);
}

TEST_CASE("Processor WRTRAM writes M into the high-order half and the ALU output of the following microinstruction into the low-order half of the control RAM word addressed when T was loaded, as the manual 8.5 WRTRAM microcode does") {
  const int                  ac0  = 3;
  const int                  ac1  = 2;
  const int                  ac3  = 0;
  const unsigned short       high = 0132;
  const unsigned short       low  = 0100325;
  const int                  loca = 0325;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac0, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac0, high);
  processor.loadableRegisters().loadR(ac1, loca);
  processor.loadableRegisters().loadR(ac3, low);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  processor.cycle();
  const MicroInstruction& written = processor.controlRAM().read(loca);
  CHECK(written.bs()   == BusSource::READ_MD);
  CHECK(written.f1()   == SpecialFunction1::TASK);
  CHECK(written.loadL());
  CHECK(written.next() == loca);
}

TEST_CASE("Processor RDRAM ANDs the addressed control RAM halfword onto the BUS of the following microinstruction, as the manual 8.5 RDRAM microcode does") {
  const int                  ac1             = 2;
  const int                  r5              = 5;
  const unsigned short       highHalfAddress = 02000;
  const unsigned short       lowHalfAddress  = 0;
  const unsigned short       emptyHigh       = 010;
  const unsigned short       emptyLow        = 0102000;
  const unsigned short       mask            = 0177400;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_103B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac1, highHalfAddress);
  processor.loadableRegisters().loadR(r5, mask);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == emptyHigh);
  processor.loadableRegisters().loadR(ac1, lowHalfAddress);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == (emptyLow & mask));
}

TEST_CASE("Processor RDRAM with RAM/ROM set reads the control ROM, ROM0, at the address of the following microinstruction, in which the read takes place, as the manual 8.8 caveat 2 example T_AC1, RDRAM, :X does; ContrAlto 2 throws NotImplementedException instead") {
  const int                  ac1             = 2;
  const unsigned short       romLowAddress   = 04777;
  const unsigned short       romHighAddress  = 06777;
  const unsigned int         invertedBits    = 0x00088400u;
  const int                  halfwordBits    = 16;
  const unsigned int         readInstruction = withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_101B);
  const unsigned int         halfwords       = readInstruction ^ invertedBits;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, readInstruction);
  memory.store(MI_101B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac1, romLowAddress);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == Word16::fromUnsignedInt(halfwords));
  processor.loadableRegisters().loadR(ac1, romHighAddress);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == Word16::fromUnsignedInt(halfwords >> halfwordBits));
}

TEST_CASE("Processor SWMODE moves the emulator to RAM0 after the following microinstruction, whose NEXT, modified as JMPRAM's BUS does, addresses the first RAM microinstruction: a microinstruction written with WRTRAM runs (manual 8.4, 8.5)") {
  const int                  ac0              = 3;
  const int                  ac1              = 2;
  const int                  ac3              = 0;
  const int                  r5               = 5;
  const int                  novem            = 0104;
  const int                  ramStart         = 0325;
  const unsigned int         ramInvertedBits  = 0x00088400u;
  const int                  halfwordBits     = 16;
  const unsigned short       word             = 0123456;
  const unsigned int         ramMicroword     = microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD) ^ ramInvertedBits;
  const int                  cyclesToRAMStart = 7;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac0, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::SWMODE, SpecialFunction2::BUS, LOAD, KEEP), novem));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac0, Word16::fromUnsignedInt(ramMicroword >> halfwordBits));
  processor.loadableRegisters().loadR(ac1, ramStart);
  processor.loadableRegisters().loadR(ac3, Word16::fromUnsignedInt(ramMicroword));
  processor.loadableRegisters().loadR(r5, word);
  for (int cycle = 0; cycle < cyclesToRAMStart - 1; cycle++) {
    processor.cycle();
  }
  CHECK(processor.bank(Task::EMULATOR) == MicroInstructionBank::RAM0);
  CHECK(processor.onDeckAddress() == ramStart);
  processor.cycle();
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor in the 3K RAM configuration writes with WRTRAM into the RAM bank BANKSEL selects, and SWMODE moves the emulator from ROM0 to RAM1 when the following microinstruction's NEXT, as modified, has NEXT[1] set and NEXT[2] clear (manual 8.2, 8.4)") {
  const ThreeKRAMConfiguration threeKRAM;
  const int                    ac0              = 3;
  const int                    ac1              = 2;
  const int                    ac3              = 0;
  const int                    r5               = 5;
  const int                    novem            = 0104;
  const int                    ram1Start        = 0525;
  const unsigned short         ram1Address      = 010525;
  const unsigned int           ramInvertedBits  = 0x00088400u;
  const int                    halfwordBits     = 16;
  const unsigned short         word             = 0123456;
  const unsigned int           ramMicroword     = microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD) ^ ramInvertedBits;
  const int                    cyclesToRAMStart = 7;
  MicroInstructionMemoryFake   memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac0, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::SWMODE, SpecialFunction2::BUS, LOAD, KEEP), novem));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac0, Word16::fromUnsignedInt(ramMicroword >> halfwordBits));
  processor.loadableRegisters().loadR(ac1, ram1Address);
  processor.loadableRegisters().loadR(ac3, Word16::fromUnsignedInt(ramMicroword));
  processor.loadableRegisters().loadR(r5, word);
  for (int cycle = 0; cycle < cyclesToRAMStart - 1; cycle++) {
    processor.cycle();
  }
  CHECK(processor.bank(Task::EMULATOR) == MicroInstructionBank::RAM1);
  CHECK(processor.onDeckAddress() == ram1Start);
  processor.cycle();
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor in the 3K RAM configuration lets ESRB<- choose the emulator's S register bank from BUS[12-14] (manual 8.7)") {
  const ThreeKRAMConfiguration threeKRAM;
  const int                    r5    = 5;
  const int                    s5    = 5;
  const unsigned short         bank3 = 06;
  const unsigned short         word  = 0123456;
  MicroInstructionMemoryFake   memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::ESRB, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, microInstructionWord(s5, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, bank3);
  processor.loadableRegisters().loadS(3, s5, word);
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor in the 3K RAM configuration lets SLOCATION_ load the S register of the bank the emulator is on when ESRB<- is in the same microinstruction: the new bank takes effect after it") {
  const ThreeKRAMConfiguration threeKRAM;
  const int                    s5        = 5;
  const unsigned short         m         = 0123456;
  const unsigned short         bank7Word = 0154321;
  MicroInstructionMemoryFake   memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(s5, ALUFunction::BUS, EmulatorFunctions::LOAD_SLOCATION, EmulatorFunctions::ESRB, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, microInstructionWord(s5, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadM(m);
  processor.loadableRegisters().loadS(7, s5, bank7Word);
  processor.cycle();
  CHECK(processor.registers().s(0, s5) == m);
  CHECK(processor.registers().s(7, s5) == bank7Word);
  processor.cycle();
  CHECK(processor.registers().l() == bank7Word);
}

TEST_CASE("Processor in the 3K RAM configuration lets _SLOCATION read the S register of the bank the emulator is on when ESRB<- is in the same microinstruction, and ESRB<- take the bank from that word: the new bank takes effect after it") {
  const ThreeKRAMConfiguration threeKRAM;
  const int                    s5        = 5;
  const unsigned short         bank3     = 06;
  const unsigned short         bank3Word = 0154321;
  MicroInstructionMemoryFake   memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(s5, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, EmulatorFunctions::ESRB, SpecialFunction2::NONE, KEEP, LOAD), MI_100B));
  memory.store(MI_100B, microInstructionWord(s5, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadS(0, s5, bank3);
  processor.loadableRegisters().loadS(3, s5, bank3Word);
  processor.cycle();
  CHECK(processor.registers().l() == bank3);
  processor.cycle();
  CHECK(processor.registers().l() == bank3Word);
}

TEST_CASE("Processor RMR<- loads the reset mode register from the emulator's BUS, leaving the emulator in its bank until a reset (manual 8.4)") {
  const int                  r5             = 5;
  const unsigned short       emulatorInRAM0 = 0177776;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RMR, SpecialFunction2::NONE, KEEP, KEEP));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, emulatorInRAM0);
  processor.cycle();
  CHECK(processor.resetModeRegister() == emulatorInRAM0);
  CHECK(processor.bank(Task::EMULATOR) == MicroInstructionBank::ROM0);
}

TEST_CASE("Processor leaves F1s 10B to 13B to the task-specific functions of tasks that are not RAM-related: there they are not SWMODE, WRTRAM, RDRAM and RMR<- (manual 8.1)") {
  const unsigned short   allOnes       = 0177777;
  const unsigned short   word          = 0123456;
  const SpecialFunction1 ramRelated[4] = {RAMRelatedFunctions::SWMODE, RAMRelatedFunctions::WRTRAM, RAMRelatedFunctions::RDRAM, RAMRelatedFunctions::RMR};
  const int              cycles        = 3;
  for (const SpecialFunction1 f1 : ramRelated) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
    memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, f1, SpecialFunction2::NONE, LOAD, KEEP), MI_101B));
    XMMainMemory             mainMemory(&NO_DEVICES);
    Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    TaskSpecificFunctionsSpy functions(0);
    processor.connect(Task::KSEC, &functions);
    processor.loadableRegisters().loadR(R0, word);
    processor.priorityEncoder()->assertWakeup(Task::KSEC);
    for (int cycle = 0; cycle < cycles; cycle++) {
      processor.cycle();
    }
    CHECK(functions.f1() == f1);
    CHECK(processor.bank(Task::KSEC) == MicroInstructionBank::ROM0);
    CHECK(processor.resetModeRegister() == allOnes);
  }
}

TEST_CASE("Processor ANDs the control RAM halfword of an RDRAM in the emulator's post-TASK microinstruction onto the BUS of the microinstruction that follows in time, the new task's, which is not RAM-related, and not onto the emulator's next one: the a25 latch acts in the next cycle whatever task runs then (217812E CRAM3K sh.8; SALTO and MAME the same); ContrAlto 2 holds it for the emulator's next microinstruction") {
  const int                  ac1             = 2;
  const int                  highHalfAddress = 02000;
  const unsigned short       emptyHigh       = 010;
  const unsigned short       allOnes         = 0177777;
  const int                  kStart          = 020;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), kStart));
  memory.store(kStart, withNext(TASK_SWITCH, kStart + 1));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.loadableRegisters().loadR(ac1, highHalfAddress);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.registers().l() == emptyHigh);
  processor.priorityEncoder()->removeWakeup(Task::KSEC);
  while (processor.onDeckTask() != Task::EMULATOR) {
    processor.cycle();
  }
  processor.cycle();
  CHECK(processor.registers().l() == allOnes);
}

TEST_CASE("Processor loads the control RAM address register whenever any task loads T, as ContrAlto 2 does: the emulator's WRTRAM after another task loaded T writes where that task addressed (manual 8.2)") {
  const int                  ac0    = 3;
  const int                  ac1    = 2;
  const int                  ac3    = 0;
  const unsigned short       high   = 0132;
  const unsigned short       low    = 0100325;
  const int                  loca   = 0325;
  const int                  kStart = 020;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(ac0, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_103B));
  memory.store(KSEC_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), kStart));
  memory.store(kStart, withNext(TASK_SWITCH, kStart + 1));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.loadableRegisters().loadR(ac0, high);
  processor.loadableRegisters().loadR(ac1, loca);
  processor.loadableRegisters().loadR(ac3, low);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  processor.priorityEncoder()->removeWakeup(Task::KSEC);
  while (processor.onDeckAddress() != MI_103B) {
    processor.cycle();
  }
  CHECK(processor.controlRAM().read(loca).next() == loca);
}

TEST_CASE("Processor writes with a WRTRAM in the emulator's post-TASK microinstruction the ALU output of the microinstruction that follows in time, the new task's, which is not RAM-related, at the address loaded before it: the a25 latch acts in the next cycle whatever task runs then (217812E CRAM3K sh.8; SALTO and MAME the same); ContrAlto 2 writes the emulator's next ALU output") {
  const int                  ac0       = 3;
  const int                  ac1       = 2;
  const int                  ac3       = 0;
  const unsigned short       high      = 0132;
  const unsigned short       low       = 0100777;
  const int                  loca      = 0325;
  const int                  addressed = 0;
  const int                  kStart    = 020;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac0, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(KSEC_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), kStart));
  memory.store(kStart, withNext(TASK_SWITCH, kStart + 1));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.loadableRegisters().loadR(ac0, high);
  processor.loadableRegisters().loadR(ac1, loca);
  processor.loadableRegisters().loadR(ac3, low);
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  processor.priorityEncoder()->removeWakeup(Task::KSEC);
  while (processor.onDeckAddress() != MI_102B) {
    processor.cycle();
  }
  CHECK(processor.controlRAM().read(addressed).next() == loca);
  CHECK(processor.controlRAM().read(loca).next() == 0);
}

TEST_CASE("Processor WRTRAM writes where the T load of the WRTRAM microinstruction itself addressed, not where the following microinstruction's T load does (manual 8.2: the load may take place as late as the WRTRAM)") {
  const int                  ac1       = 2;
  const int                  ac3       = 0;
  const unsigned short       low       = 0100777;
  const int                  loca      = 0325;
  const int                  elsewhere = 0777;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, LOAD, LOAD), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, LOAD), MI_101B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac1, loca);
  processor.loadableRegisters().loadR(ac3, low);
  processor.cycle();
  processor.cycle();
  processor.cycle();
  CHECK(processor.controlRAM().read(loca).next() == elsewhere);
  CHECK(processor.controlRAM().read(elsewhere).next() == 0);
}

TEST_CASE("Processor RDRAM stops the system clock for one cycle after the following microinstruction, which runs in the next cycle and so takes 2 cycles (manual 8.8 caveat 1; 217812E CRAM3K sh.8: NxtClkInh is asserted while the following microinstruction is in the MIR); Interim before spent the stopped cycle first") {
  const int                  ac1             = 2;
  const int                  highHalfAddress = 02000;
  const unsigned short       emptyHigh       = 010;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac1, highHalfAddress);
  processor.cycle();
  processor.cycle();
  CHECK(processor.onDeckAddress() == MI_101B);
  CHECK(processor.registers().l() == emptyHigh);
  processor.cycle();
  CHECK(processor.onDeckAddress() == MI_101B);
  processor.cycle();
  CHECK(processor.onDeckAddress() == MI_102B);
}

TEST_CASE("Processor loads the current task register for a TASK in the microinstruction following an RDRAM at the end of the stopped cycle, when the clock that loads it ticks again, so the next task is chosen among the wakeups raised during the stop (CTL3K sh.7: U27 loads CT on SYSCLK; 216339G sh.14: CSYSCLK is gated by STOPCLK'; 217812E CRAM3K sh.8)") {
  const int                  ac1             = 2;
  const int                  highHalfAddress = 02000;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, withNext(TASK_SWITCH, MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  processor.connect(Task::KSEC, &functions);
  processor.loadableRegisters().loadR(ac1, highHalfAddress);
  processor.cycle();
  processor.cycle();
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  processor.cycle();
  CHECK(processor.onDeckAddress() == MI_101B);
  processor.cycle();
  CHECK(processor.onDeckTask() == Task::KSEC);
}

TEST_CASE("Processor keeps the system clock running after F1s 11B and 12B of a task that is not RAM-related: there they are not WRTRAM and RDRAM (manual 8.1, 8.8 caveat 1)") {
  const SpecialFunction1 ramFunctions[2] = {RAMRelatedFunctions::WRTRAM, RAMRelatedFunctions::RDRAM};
  const unsigned short   word            = 0123456;
  const int              kNext           = 020;
  for (const SpecialFunction1 f1 : ramFunctions) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(TASK_SWITCH, MI_100B));
    memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, f1, SpecialFunction2::NONE, KEEP, KEEP), kNext));
    memory.store(kNext, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), kNext + 1));
    XMMainMemory             mainMemory(&NO_DEVICES);
    Processor                processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
    TaskSpecificFunctionsSpy functions(0);
    processor.connect(Task::KSEC, &functions);
    processor.loadableRegisters().loadR(R0, word);
    processor.priorityEncoder()->assertWakeup(Task::KSEC);
    processor.cycle();
    processor.cycle();
    processor.cycle();
    processor.cycle();
    CHECK(processor.onDeckAddress() == kNext + 1);
    CHECK(processor.registers().l() == word);
  }
}

TEST_CASE("Processor WRTRAM stops the system clock for one cycle after the following microinstruction, which runs in the next cycle and so takes 2 cycles (manual 8.8 caveat 1: the data is stored at the end of the first microinstruction time; 217812E CRAM3K sh.8); Interim before spent the stopped cycle first") {
  const int                  ac0  = 3;
  const int                  ac3  = 0;
  const unsigned short       high = 0132;
  const unsigned short       low  = 0100325;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac0, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(ac0, high);
  processor.loadableRegisters().loadR(ac3, low);
  processor.cycle();
  processor.cycle();
  CHECK(processor.onDeckAddress() == MI_101B);
  CHECK(processor.registers().l() == low);
  processor.cycle();
  CHECK(processor.onDeckAddress() == MI_101B);
  processor.cycle();
  CHECK(processor.onDeckAddress() == MI_102B);
}

TEST_CASE("Processor on the Alto I runs the manual's MAR_FOO; T_FIE; L_MD, WRTRAM; L_MD; writing the odd word into the RAM: the last microinstruction runs before the stopped cycle, while MD is still good, and the data is stored at the end of the first microinstruction time (manual 8.8 caveat 1; Alto I CRAM p.1, 217812E CRAM3K sh.8: NXTCLKINH stretches the following microinstruction); Interim before wrote 177777, the unlatched MD after the reference ended") {
  const int                  r5       = 5;
  const int                  r6       = 6;
  const unsigned short       foo      = 01234;
  const unsigned short       evenWord = 0132;
  const unsigned short       oddWord  = 0100325;
  const int                  fie      = 0325;
  const int                  written  = 7;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_103B));
  AltoIMainMemory       mainMemory(&NO_DEVICES);
  const AltoISystemType altoI;
  Processor             processor(&memory, &NO_CONSTANTS, &mainMemory, &altoI, &ONE_K_RAM, &NO_DISPATCH_PROM);
  mainMemory.write(foo, evenWord);
  mainMemory.write(foo + 1, oddWord);
  processor.loadableRegisters().loadR(r5, foo);
  processor.loadableRegisters().loadR(r6, fie);
  for (int cycle = 0; cycle < written; cycle++) {
    processor.cycle();
  }
  CHECK(processor.registers().l() == oddWord);
  CHECK(processor.controlRAM().read(fie).next() == fie);
}

TEST_CASE("Processor in the 3K RAM configuration WRTRAM with BANKSEL 3 writes the RAM2 word BANKSEL 2 addresses, as CRBAD(00-01) decode BANKSEL 2 and 3 alike (217812E sheet 11 a47, a45e, a57b-d, a48), where Interim halted") {
  const ThreeKRAMConfiguration threeKRAM;
  const int                    ac1          = 2;
  const int                    ac3          = 0;
  const unsigned short         addresses[2] = {020123, 030123};
  const unsigned short         high         = 0132;
  const unsigned short         low          = 0100325;
  const int                    word         = 0123;
  const int                    cycles       = 4;
  unsigned int                 written[2];
  for (int bank = 0; bank < 2; bank++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
    memory.store(MI_100B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
    XMMainMemory mainMemory(&NO_DEVICES);
    Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadR(ac1, addresses[bank]);
    processor.loadableRegisters().loadR(ac3, low);
    processor.loadableRegisters().loadM(high);
    for (int cycle = 0; cycle < cycles; cycle++) {
      processor.cycle();
    }
    CHECK_FALSE(processor.isHalted());
    written[bank] = processor.controlRAM().read(MicroInstructionBank::RAM2, word).word();
  }
  CHECK(written[0] != 0);
  CHECK(written[1] == written[0]);
}

TEST_CASE("Processor in the 3K RAM configuration WRTRAM into RAM1 or RAM2 stops the system clock for one cycle too, after the following microinstruction, which so takes 2 cycles (manual 8.8 caveat 1; 217812E CRAM3K sh.8)") {
  const ThreeKRAMConfiguration threeKRAM;
  const unsigned short         ramAddresses[2] = {010525, 020525};
  const int                    ram1Words       = 02525;
  const int                    ram2Words       = 04525;
  const int                    ramWords[2]     = {ram1Words, ram2Words};
  const int                    ac0             = 3;
  const int                    ac1             = 2;
  const int                    ac3             = 0;
  const unsigned short         high            = 0132;
  const unsigned short         low             = 0100325;
  for (int bank = 0; bank < 2; bank++) {
    MicroInstructionMemoryFake memory;
    memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
    memory.store(MI_100B, withNext(microInstructionWord(ac0, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, KEEP, LOAD), MI_101B));
    memory.store(MI_101B, withNext(microInstructionWord(ac3, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
    memory.store(MI_102B, withNext(NO_OPERATION, MI_103B));
    XMMainMemory mainMemory(&NO_DEVICES);
    Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
    processor.loadableRegisters().loadR(ac1, ramAddresses[bank]);
    processor.loadableRegisters().loadR(ac0, high);
    processor.loadableRegisters().loadR(ac3, low);
    processor.cycle();
    processor.cycle();
    processor.cycle();
    CHECK(processor.onDeckAddress() == MI_102B);
    CHECK(processor.registers().l() == low);
    processor.cycle();
    CHECK(processor.onDeckAddress() == MI_102B);
    processor.cycle();
    CHECK(processor.onDeckAddress() == MI_103B);
    CHECK(processor.controlRAM().read(ramWords[bank]).word() != 0);
  }
}

TEST_CASE("Processor lets the memory run while the system clock is stopped: the stopped cycle counts as a cycle of the memory reference, so _MD two microinstructions after an RDRAM in cycle 2 does not wait (manual 8.8 caveat 1; AltoIICode3.mu EIDFCT: SysClk may stop for one cycle, so MD_ must happen in cycle 3)") {
  const int                  r5      = 5;
  const int                  ac1     = 2;
  const unsigned short       address = 01234;
  const unsigned short       word    = 0123456;
  const int                  fetch   = 5;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_103B));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  mainMemory.write(address, word);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < fetch; cycle++) {
    processor.cycle();
  }
  CHECK(processor.onDeckAddress() == MI_103B);
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor reports to its ClockStopObserver an RDRAM or WRTRAM whose stopped cycle coincides with a memory wait of the following microinstruction, whose results the manual leaves unspecified, and spends the stop within the wait, as NxtClkInh lasts one cycle while the memory wait holds the clock (manual 8.8 caveat 1; 217812E CRAM3K sh.8)") {
  const int                  r5      = 5;
  const int                  ac1     = 2;
  const unsigned short       address = 01234;
  const unsigned short       word    = 0123456;
  const int                  fetch   = 5;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::WRTRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  XMMainMemory         mainMemory(&NO_DEVICES);
  Processor            processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  ClockStopObserverSpy observer;
  processor.connectClockStopObserver(&observer);
  mainMemory.write(address, word);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < fetch; cycle++) {
    processor.cycle();
  }
  CHECK(observer.coincidences() == 1);
  CHECK(observer.task() == Task::EMULATOR);
  CHECK(observer.address() == MI_101B);
  CHECK(processor.onDeckAddress() == MI_102B);
  CHECK(processor.registers().l() == word);
}

TEST_CASE("Processor reports nothing to its ClockStopObserver when the microinstruction following an RDRAM or WRTRAM runs without a memory wait, as the manual 8.8 asks of microcode") {
  const int                  r5      = 5;
  const int                  ac1     = 2;
  const unsigned short       address = 01234;
  const int                  fetch   = 5;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_103B));
  XMMainMemory         mainMemory(&NO_DEVICES);
  Processor            processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  ClockStopObserverSpy observer;
  processor.connectClockStopObserver(&observer);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < fetch; cycle++) {
    processor.cycle();
  }
  CHECK(observer.coincidences() == 0);
}

TEST_CASE("Processor stops the system clock in each cycle memory suspends a microinstruction, as the AIM's STOP' does for _MD before the word is ready and MAR_ while memory is busy (217173G sheet 11 STOP'; 216339G sheet 14), and in the cycle RDRAM or WRTRAM stops it, as NxtClkInh does through STOPCLK' (217812E CRAM3K sh.8; manual 8.8), and in no other cycle") {
  const int                  r5              = 5;
  const int                  ac1             = 2;
  const unsigned short       address         = 01234;
  const int                  cycles          = 9;
  const bool                 stopped[cycles] = { false, false, true, true, false, false, false, true, false };
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, withNext(NO_OPERATION, MI_101B));
  memory.store(MI_101B, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), MI_102B));
  memory.store(MI_102B, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_103B));
  memory.store(MI_103B, withNext(NO_OPERATION, MI_104B));
  memory.store(MI_104B, withNext(NO_OPERATION, MI_105B));
  XMMainMemory               mainMemory(&NO_DEVICES);
  Processor                  processor(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  processor.loadableRegisters().loadR(r5, address);
  for (int cycle = 0; cycle < cycles; cycle++) {
    processor.cycle();
    CHECK(processor.stopsSystemClock() == stopped[cycle]);
  }
}

static void storeSnapshotProgram(MicroInstructionMemoryFake& memory) {
  const int r5 = 5;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::LOAD_MAR, SpecialFunction2::NONE, KEEP, KEEP), 1));
  memory.store(1, withNext(microInstructionWord(r5, ALUFunction::BUS_PLUS_T, BusSource::READ_R, SpecialFunction1::TASK, SpecialFunction2::NONE, LOAD, LOAD), 2));
  memory.store(2, withNext(microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_MD, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), 3));
  memory.store(3, withNext(microInstructionWord(r5, ALUFunction::BUS_PLUS_1, BusSource::READ_R, SpecialFunction1::TASK, SpecialFunction2::NONE, LOAD, KEEP), EMULATOR_START));
  memory.store(KSEC_START, withNext(microInstructionWord(R0, ALUFunction::BUS_PLUS_1, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), 5));
  memory.store(5, withNext(TASK_SWITCH, KSEC_START));
}

TEST_CASE("Processor restored from a snapshot runs on as the one saved: registers, control RAM and banks, MPCs, wakeups, the task on deck and the memory reference under way") {
  const int                  savedCycles = 7;
  const int                  laterCycles = 20;
  const int                  r5          = 5;
  MicroInstructionMemoryFake memory;
  storeSnapshotProgram(memory);
  XMMainMemory mainMemory(&NO_DEVICES);
  mainMemory.write(0123, 0456);
  Processor saved(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  Processor restored(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  saved.loadableRegisters().loadR(r5, 0123);
  saved.priorityEncoder()->assertWakeup(Task::KSEC);
  for (int cycle = 0; cycle < savedCycles; cycle++) {
    saved.cycle();
  }
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(restored.currentTask() == saved.currentTask());
  CHECK(restored.onDeckTask() == saved.onDeckTask());
  CHECK(restored.onDeckAddress() == saved.onDeckAddress());
  CHECK(restored.memoryInterface().mar() == 0123);
  for (int cycle = 0; cycle < laterCycles; cycle++) {
    saved.cycle();
    restored.cycle();
    CHECK(restored.registers().l() == saved.registers().l());
    CHECK(restored.registers().t() == saved.registers().t());
    CHECK(restored.mpc(Task::EMULATOR) == saved.mpc(Task::EMULATOR));
    CHECK(restored.mpc(Task::KSEC) == saved.mpc(Task::KSEC));
    CHECK(restored.currentTask() == saved.currentTask());
  }
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("Processor restored from a snapshot taken between a TASK in the microinstruction following an RDRAM and the end of the stopped cycle loads the current task register at the end of that cycle, as the one saved (CTL3K sh.7 U27; 217812E CRAM3K sh.8)") {
  const int                  ac1             = 2;
  const int                  highHalfAddress = 02000;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(ac1, ALUFunction::BUS, BusSource::READ_R, RAMRelatedFunctions::RDRAM, SpecialFunction2::NONE, LOAD, KEEP), MI_100B));
  memory.store(MI_100B, withNext(TASK_SWITCH, MI_101B));
  memory.store(MI_101B, withNext(NO_OPERATION, MI_102B));
  XMMainMemory             mainMemory(&NO_DEVICES);
  Processor                saved(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  Processor                restored(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  TaskSpecificFunctionsSpy functions(0);
  restored.connect(Task::KSEC, &functions);
  saved.loadableRegisters().loadR(ac1, highHalfAddress);
  saved.cycle();
  saved.cycle();
  SnapshotCopy::copy(saved, &restored);
  restored.priorityEncoder()->assertWakeup(Task::KSEC);
  restored.cycle();
  CHECK(restored.onDeckAddress() == MI_101B);
  restored.cycle();
  CHECK(restored.onDeckTask() == Task::KSEC);
}

TEST_CASE("Processor restored from a snapshot taken while a software boot holds RESET holds it for the rest of the 16 cycles, as the one saved, and runs the emulator's microinstruction at 0 in the cycle after them (218094B CTL3K sh.7 82S23 U38; patent 4103330 col.6)") {
  const int                  r6         = 6;
  const int                  r7         = 7;
  const int                  sio        = 012;
  const int                  bootCycles = 3;
  const int                  heldCycles = 5;
  const unsigned short       first      = 0111111;
  const unsigned short       last       = 0122222;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r6, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), sio));
  memory.store(sio, withNext(STARTF_FROM_R5, BOOTING));
  memory.store(BOOTING, withNext(microInstructionWord(r7, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD), AFTER_BOOTING));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    saved(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  Processor    restored(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  saved.loadableRegisters().loadR(R_SOFTWARE_BOOT, SOFTWARE_BOOT);
  saved.loadableRegisters().loadR(r6, first);
  saved.loadableRegisters().loadR(r7, last);
  for (int cycle = 0; cycle < bootCycles + heldCycles; cycle++) {
    saved.cycle();
  }
  SnapshotCopy::copy(saved, &restored);
  for (int cycle = heldCycles; cycle < RESET_CYCLES; cycle++) {
    restored.cycle();
  }
  CHECK(restored.registers().l() == last);
  CHECK(restored.onDeckAddress() == EMULATOR_START);
  restored.cycle();
  CHECK(restored.registers().l() == first);
  CHECK(restored.onDeckAddress() == sio);
}

TEST_CASE("Processor restored from a snapshot of a halted Processor is halted, for the reason it halted") {
  const unsigned int         undefined = microInstructionWord(R0, ALUFunction::BUS, BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17, KEEP, KEEP);
  RefusingFunctionsFake      refusing;
  MicroInstructionMemoryFake memory;
  memory.store(EMULATOR_START, undefined);
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    saved(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  Processor    restored(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM);
  saved.connect(Task::EMULATOR, &refusing);
  saved.cycle();
  REQUIRE(saved.isHalted());
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.isHalted());
  CHECK(restored.haltReason() == saved.haltReason());
}

TEST_CASE("Processor restored from a snapshot reads the S register bank its emulator selected with ESRB<- before it was saved (manual 8.7)") {
  const ThreeKRAMConfiguration threeKRAM;
  const int                    r5    = 5;
  const int                    s5    = 5;
  const unsigned short         bank3 = 06;
  const unsigned short         word  = 0123456;
  MicroInstructionMemoryFake   memory;
  memory.store(EMULATOR_START, withNext(microInstructionWord(r5, ALUFunction::BUS, BusSource::READ_R, EmulatorFunctions::ESRB, SpecialFunction2::NONE, KEEP, KEEP), MI_100B));
  memory.store(MI_100B, microInstructionWord(s5, ALUFunction::BUS, EmulatorFunctions::READ_SLOCATION, SpecialFunction1::NONE, SpecialFunction2::NONE, KEEP, LOAD));
  XMMainMemory mainMemory(&NO_DEVICES);
  Processor    saved(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  Processor    restored(&memory, &NO_CONSTANTS, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM);
  saved.loadableRegisters().loadR(r5, bank3);
  saved.loadableRegisters().loadS(3, s5, word);
  saved.cycle();
  SnapshotCopy::copy(saved, &restored);
  restored.cycle();
  CHECK(restored.registers().l() == word);
}
