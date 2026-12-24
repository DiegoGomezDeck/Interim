#include "doctest.h"

#include "cpu/ALUFunction.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "fakes/MicroWords.hpp"


TEST_CASE("MicroInstruction keeps the 32-bit word it decodes, which RDRAM reads a half of (manual 8.5)") {
  const unsigned int word = 0x8765C321u;
  CHECK(MicroInstruction(word).word() == word);
}

TEST_CASE("MicroInstruction NEXT is the low 10 bits, the address of the next microinstruction") {
  CHECK(MicroInstruction(0x000003FFu).next() == 0x3FF);
  CHECK(MicroInstruction(0xFFFFFC00u).next() == 0x000);
}

TEST_CASE("MicroInstruction RSEL is the top 5 bits, selecting an R register") {
  CHECK(MicroInstruction(0xF8000000u).rsel() == 0x1F);
  CHECK(MicroInstruction(0x07FFFFFFu).rsel() == 0x00);
}

TEST_CASE("MicroInstruction ALUF is the 4 bits after RSEL, selecting the ALU function") {
  CHECK(MicroInstruction(0x07800000u).aluf() == ALUFunction::UNDEFINED_17);
  CHECK(MicroInstruction(0xF87FFFFFu).aluf() == ALUFunction::BUS);
}

TEST_CASE("MicroInstruction BS is the 3 bits after ALUF, selecting the bus source") {
  CHECK(MicroInstruction(0x00700000u).bs() == BusSource::READ_DISP);
  CHECK(MicroInstruction(0xFF8FFFFFu).bs() == BusSource::READ_R);
}

TEST_CASE("MicroInstruction F1 is the 4 bits after BS, the first special function") {
  CHECK(MicroInstruction(0x000F0000u).f1() == SpecialFunction1::TASK_SPECIFIC_17);
  CHECK(MicroInstruction(0xFFF0FFFFu).f1() == SpecialFunction1::NONE);
}

TEST_CASE("MicroInstruction has a task-specific F1 when F1 is 10B or more: the first eight F1s are interpreted identically by all tasks (manual 2.1)") {
  const int f1Offset          = 16;
  const int firstTaskSpecific = 010;
  const int functions         = 020;
  for (int f1 = 0; f1 < functions; f1++) {
    CHECK(MicroInstruction((unsigned int) f1 << f1Offset).hasTaskSpecificF1() == (f1 >= firstTaskSpecific));
  }
}

TEST_CASE("MicroInstruction F2 is the 4 bits after F1, the second special function") {
  CHECK(MicroInstruction(0x0000F000u).f2() == SpecialFunction2::TASK_SPECIFIC_17);
  CHECK(MicroInstruction(0xFFFF0FFFu).f2() == SpecialFunction2::NONE);
}

TEST_CASE("MicroInstruction has a task-specific F2 when F2 is 10B or more: the first eight F2s are interpreted identically by all tasks (manual 2.1)") {
  const int f2Offset          = 12;
  const int firstTaskSpecific = 010;
  const int functions         = 020;
  for (int f2 = 0; f2 < functions; f2++) {
    CHECK(MicroInstruction((unsigned int) f2 << f2Offset).hasTaskSpecificF2() == (f2 >= firstTaskSpecific));
  }
}

TEST_CASE("MicroInstruction concerns its task when its F1, F2 or BS is task-specific, or when its F2 is MD_, which the Trident decodes to gate its input onto the BUS; not when a CONSTANT leaves BS undecoded (manual 2.1; TriConBody.mu)") {
  CHECK(MicroInstruction(MicroWords::f1(SpecialFunction1::TASK_SPECIFIC_10)).concernsItsTask());
  CHECK(MicroInstruction(MicroWords::f2(SpecialFunction2::TASK_SPECIFIC_10)).concernsItsTask());
  CHECK(MicroInstruction(MicroWords::bs(BusSource::TASK_SPECIFIC_3)).concernsItsTask());
  CHECK(MicroInstruction(MicroWords::f2(SpecialFunction2::LOAD_MD)).concernsItsTask());
  CHECK_FALSE(MicroInstruction(MicroWords::bs(BusSource::TASK_SPECIFIC_3) | MicroWords::f1(SpecialFunction1::CONSTANT)).concernsItsTask());
  CHECK_FALSE(MicroInstruction(MicroWords::bs(BusSource::READ_MD) | MicroWords::f1(SpecialFunction1::BLOCK) | MicroWords::f2(SpecialFunction2::BUS_EQUALS_ZERO)).concernsItsTask());
}

TEST_CASE("MicroInstruction LoadT is bit 11, the one after F2") {
  CHECK(MicroInstruction(0x00000800u).loadT());
  CHECK_FALSE(MicroInstruction(0xFFFFF7FFu).loadT());
}

TEST_CASE("MicroInstruction LoadL is bit 10, the one after LoadT") {
  CHECK(MicroInstruction(0x00000400u).loadL());
  CHECK_FALSE(MicroInstruction(0xFFFFFBFFu).loadL());
}

TEST_CASE("MicroInstruction decodes every field of an all-ones word to its largest value") {
  const MicroInstruction allOnes = MicroInstruction(0xFFFFFFFFu);
  CHECK(allOnes.rsel() == 037);
  CHECK(allOnes.aluf() == ALUFunction::UNDEFINED_17);
  CHECK(allOnes.bs()   == BusSource::READ_DISP);
  CHECK(allOnes.f1()   == SpecialFunction1::TASK_SPECIFIC_17);
  CHECK(allOnes.f2()   == SpecialFunction2::TASK_SPECIFIC_17);
  CHECK(allOnes.loadT());
  CHECK(allOnes.loadL());
  CHECK(allOnes.next() == 01777);
}

TEST_CASE("MicroInstruction decodes a hand-assembled L<-R37+T, TASK, NEXT 1234 (octal), codes from the Alto Hardware Manual") {
  const unsigned int     lFromR37PlusTThenTask = 0xFB82069Cu;
  const int              r37                   = 037;
  const int              next1234              = 01234;
  const MicroInstruction instruction           = MicroInstruction(lFromR37PlusTThenTask);
  CHECK(instruction.rsel() == r37);
  CHECK(instruction.aluf() == ALUFunction::BUS_PLUS_T);
  CHECK(instruction.bs()   == BusSource::READ_R);
  CHECK(instruction.f1()   == SpecialFunction1::TASK);
  CHECK(instruction.f2()   == SpecialFunction2::NONE);
  CHECK_FALSE(instruction.loadT());
  CHECK(instruction.loadL());
  CHECK(instruction.next() == next1234);
}

static MicroInstruction withALUF(ALUFunction aluf) {
  const int alufOffset = 23;
  return MicroInstruction((unsigned int) aluf << alufOffset);
}

TEST_CASE("MicroInstruction loads T from the ALU for ALUF BUS, BUS OR T, BUS+1, BUS-1, BUS+T+1, BUS+SKIP and BUS.T, as ContrAlto does") {
  const ALUFunction loadingTFromALU[] = { ALUFunction::BUS, ALUFunction::BUS_OR_T, ALUFunction::BUS_PLUS_1, ALUFunction::BUS_MINUS_1,
                                          ALUFunction::BUS_PLUS_T_PLUS_1, ALUFunction::BUS_PLUS_SKIP, ALUFunction::BUS_DOT_T };
  for (const ALUFunction aluf : loadingTFromALU) {
    CHECK(withALUF(aluf).loadTFromALU());
  }
}

TEST_CASE("MicroInstruction loads T from the BUS for ALUF T, BUS AND T, BUS XOR T, BUS+T, BUS-T, BUS-T-1 and BUS AND NOT T, as ContrAlto does") {
  const ALUFunction loadingTFromBUS[] = { ALUFunction::T, ALUFunction::BUS_AND_T, ALUFunction::BUS_XOR_T, ALUFunction::BUS_PLUS_T,
                                          ALUFunction::BUS_MINUS_T, ALUFunction::BUS_MINUS_T_MINUS_1, ALUFunction::BUS_AND_NOT_T };
  for (const ALUFunction aluf : loadingTFromBUS) {
    CHECK_FALSE(withALUF(aluf).loadTFromALU());
  }
}

TEST_CASE("MicroInstruction addresses the constant ROM with the 8-bit concatenation RSELECT.BS (manual 2.2)") {
  const unsigned int rselect37Bs5 = 0xF8500000u;
  const int          address      = 0375;
  CHECK(MicroInstruction(rselect37Bs5).constantAddress() == address);
}

TEST_CASE("MicroInstruction bsAlone, f1Alone and f2Alone keep one of its fields and clear the others, to tell which field a task does not emulate") {
  const MicroInstruction instruction(0xFFBBFFFFu);
  CHECK(instruction.bsAlone().rsel() == 0);
  CHECK(instruction.bsAlone().bs() == BusSource::TASK_SPECIFIC_3);
  CHECK(instruction.bsAlone().f1() == SpecialFunction1::NONE);
  CHECK(instruction.bsAlone().f2() == SpecialFunction2::NONE);
  CHECK(instruction.f1Alone().bs() == BusSource::READ_R);
  CHECK(instruction.f1Alone().f1() == SpecialFunction1::TASK_SPECIFIC_13);
  CHECK(instruction.f1Alone().f2() == SpecialFunction2::NONE);
  CHECK(instruction.f2Alone().bs() == BusSource::READ_R);
  CHECK(instruction.f2Alone().f1() == SpecialFunction1::NONE);
  CHECK(instruction.f2Alone().f2() == SpecialFunction2::TASK_SPECIFIC_17);
}

TEST_CASE("MicroInstruction loads R for BS LoadR, unless F1 or F2 is CONSTANT: then the bus source is not decoded (manual 2.1)") {
  const unsigned int loadR           = 0x00100000u;
  const unsigned int loadRConstantF1 = 0x00170000u;
  const unsigned int loadRConstantF2 = 0x00107000u;
  const unsigned int readR           = 0x00000000u;
  CHECK(MicroInstruction(loadR).loadsR());
  CHECK_FALSE(MicroInstruction(loadRConstantF1).loadsR());
  CHECK_FALSE(MicroInstruction(loadRConstantF2).loadsR());
  CHECK_FALSE(MicroInstruction(readR).loadsR());
}

TEST_CASE("MicroInstruction reads MD for BS ReadMD, unless F1 or F2 is CONSTANT: then the bus source is not decoded (manual 2.1)") {
  const unsigned int readMD           = 0x00500000u;
  const unsigned int readMDConstantF1 = 0x00570000u;
  const unsigned int readMDConstantF2 = 0x00507000u;
  const unsigned int loadR            = 0x00100000u;
  CHECK(MicroInstruction(readMD).readsMD());
  CHECK_FALSE(MicroInstruction(readMDConstantF1).readsMD());
  CHECK_FALSE(MicroInstruction(readMDConstantF2).readsMD());
  CHECK_FALSE(MicroInstruction(loadR).readsMD());
}

TEST_CASE("MicroInstruction needs the memory for MAR_, _MD and MD_, and for the last of them to get ready when it does two: MAR_ before _MD, _MD before MD_ (manual 2.3 rules b, f and g)") {
  const unsigned int none       = MicroWords::bs(BusSource::READ_R);
  const unsigned int loadMD     = MicroWords::bs(BusSource::READ_R) | MicroWords::f2(SpecialFunction2::LOAD_MD);
  const unsigned int readMD     = MicroWords::bs(BusSource::READ_MD);
  const unsigned int readLoadMD = MicroWords::bs(BusSource::READ_MD) | MicroWords::f2(SpecialFunction2::LOAD_MD);
  const unsigned int loadMAR    = MicroWords::bs(BusSource::READ_R) | MicroWords::f1(SpecialFunction1::LOAD_MAR);
  const unsigned int loadXMAR   = loadMAR | MicroWords::f2(SpecialFunction2::LOAD_MD);
  const unsigned int readMDMAR  = MicroWords::bs(BusSource::READ_MD) | MicroWords::f1(SpecialFunction1::LOAD_MAR);
  CHECK(MicroInstruction(none).memoryOperation() == MemoryOperation::NONE);
  CHECK(MicroInstruction(loadMD).memoryOperation() == MemoryOperation::LOAD_MD);
  CHECK(MicroInstruction(readMD).memoryOperation() == MemoryOperation::READ_MD);
  CHECK(MicroInstruction(readLoadMD).memoryOperation() == MemoryOperation::READ_MD);
  CHECK(MicroInstruction(loadMAR).memoryOperation() == MemoryOperation::LOAD_MAR);
  CHECK(MicroInstruction(loadXMAR).memoryOperation() == MemoryOperation::LOAD_MAR);
  CHECK(MicroInstruction(readMDMAR).memoryOperation() == MemoryOperation::LOAD_MAR);
}

TEST_CASE("MicroInstruction needs no memory for BS ReadMD when F1 or F2 is CONSTANT: then the bus source is not decoded (manual 2.1)") {
  const unsigned int constantF1 = MicroWords::bs(BusSource::READ_MD) | MicroWords::f1(SpecialFunction1::CONSTANT);
  const unsigned int constantF2 = MicroWords::bs(BusSource::READ_MD) | MicroWords::f2(SpecialFunction2::CONSTANT);
  CHECK(MicroInstruction(constantF1).memoryOperation() == MemoryOperation::NONE);
  CHECK(MicroInstruction(constantF2).memoryOperation() == MemoryOperation::NONE);
}
