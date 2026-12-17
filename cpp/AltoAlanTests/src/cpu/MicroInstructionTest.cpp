#include "doctest.h"

#include "cpu/MicroInstruction.hpp"


TEST_CASE("MicroInstruction NEXT is the low 10 bits, the address of the next microinstruction") {
  CHECK(MicroInstruction(0x000003FFu).next() == 0x3FF);
  CHECK(MicroInstruction(0xFFFFFC00u).next() == 0x000);
}

TEST_CASE("MicroInstruction RSEL is the top 5 bits, selecting an R register") {
  CHECK(MicroInstruction(0xF8000000u).rsel() == 0x1F);
  CHECK(MicroInstruction(0x07FFFFFFu).rsel() == 0x00);
}

TEST_CASE("MicroInstruction ALUF is the 4 bits after RSEL, selecting the ALU function") {
  CHECK(MicroInstruction(0x07800000u).aluFunction() == 0xF);
  CHECK(MicroInstruction(0xF87FFFFFu).aluFunction() == 0x0);
}

TEST_CASE("MicroInstruction BS is the 3 bits after ALUF, selecting the bus source") {
  CHECK(MicroInstruction(0x00700000u).busSource() == 0x7);
  CHECK(MicroInstruction(0xFF8FFFFFu).busSource() == 0x0);
}

TEST_CASE("MicroInstruction F1 is the 4 bits after BS, the first special function") {
  CHECK(MicroInstruction(0x000F0000u).f1() == 0xF);
  CHECK(MicroInstruction(0xFFF0FFFFu).f1() == 0x0);
}

TEST_CASE("MicroInstruction F2 is the 4 bits after F1, the second special function") {
  CHECK(MicroInstruction(0x0000F000u).f2() == 0xF);
  CHECK(MicroInstruction(0xFFFF0FFFu).f2() == 0x0);
}

TEST_CASE("MicroInstruction loads T when bit 11, the one after F2, is set") {
  CHECK(MicroInstruction(0x00000800u).loadsT());
  CHECK_FALSE(MicroInstruction(0xFFFFF7FFu).loadsT());
}

TEST_CASE("MicroInstruction loads L when bit 10, the one after LoadT, is set") {
  CHECK(MicroInstruction(0x00000400u).loadsL());
  CHECK_FALSE(MicroInstruction(0xFFFFFBFFu).loadsL());
}

TEST_CASE("MicroInstruction decodes every field of an all-ones word to its largest value") {
  const MicroInstruction allOnes = MicroInstruction(0xFFFFFFFFu);
  CHECK(allOnes.rsel()        == 037);
  CHECK(allOnes.aluFunction() == 017);
  CHECK(allOnes.busSource()   == 07);
  CHECK(allOnes.f1()          == 017);
  CHECK(allOnes.f2()          == 017);
  CHECK(allOnes.loadsT());
  CHECK(allOnes.loadsL());
  CHECK(allOnes.next()        == 01777);
}

TEST_CASE("MicroInstruction decodes a hand-assembled L<-R37+T, TASK, NEXT 1234 (octal), codes from the Alto Hardware Manual") {
  const unsigned int     lFromR37PlusTThenTask = 0xFB82069Cu;
  const int              r37                   = 037;
  const int              busPlusT              = 7;
  const int              readR                 = 0;
  const int              task                  = 2;
  const int              noFunction            = 0;
  const int              next1234              = 01234;
  const MicroInstruction instruction           = MicroInstruction(lFromR37PlusTThenTask);
  CHECK(instruction.rsel()        == r37);
  CHECK(instruction.aluFunction() == busPlusT);
  CHECK(instruction.busSource()   == readR);
  CHECK(instruction.f1()          == task);
  CHECK(instruction.f2()          == noFunction);
  CHECK_FALSE(instruction.loadsT());
  CHECK(instruction.loadsL());
  CHECK(instruction.next()        == next1234);
}
