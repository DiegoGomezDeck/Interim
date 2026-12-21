#include "doctest.h"

#include "cpu/ALU.hpp"

#include <stdexcept>


static const unsigned short EDGE_WORDS[] = { 0x0000, 0x0001, 0x7FFF, 0x8000, 0xFFFE, 0xFFFF };

static ALUOutput execute(ALUFunction aluf, unsigned short bus, unsigned short t) {
  return ALU().execute(aluf, bus, t, false);
}

TEST_CASE("ALU BUS passes the bus through with no carry") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const ALUOutput      output = execute(ALUFunction::BUS, bus, t);
  CHECK(output.word() == bus);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU T passes T through with no carry") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const ALUOutput      output = execute(ALUFunction::T, bus, t);
  CHECK(output.word() == t);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS OR T sets each bit set in either, with no carry") {
  const unsigned short bus      = 0xFF00;
  const unsigned short t        = 0xF0F0;
  const unsigned short eitherOn = 0xFFF0;
  const ALUOutput      output   = execute(ALUFunction::BUS_OR_T, bus, t);
  CHECK(output.word() == eitherOn);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS AND T keeps the bits set in both, with no carry") {
  const unsigned short bus    = 0xFF00;
  const unsigned short t      = 0xF0F0;
  const unsigned short bothOn = 0xF000;
  const ALUOutput      output = execute(ALUFunction::BUS_AND_T, bus, t);
  CHECK(output.word() == bothOn);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS XOR T sets the bits set in only one of them, with no carry") {
  const unsigned short bus       = 0xFF00;
  const unsigned short t         = 0xF0F0;
  const unsigned short onlyOneOn = 0x0FF0;
  const ALUOutput      output    = execute(ALUFunction::BUS_XOR_T, bus, t);
  CHECK(output.word() == onlyOneOn);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS+1 increments the bus, with no carry below 0xFFFF") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const ALUOutput      output = execute(ALUFunction::BUS_PLUS_1, bus, t);
  CHECK(output.word() == bus + 1);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS+1 of 0xFFFF wraps around to 0 and carries out") {
  const unsigned short allOnes = 0xFFFF;
  const unsigned short t       = 0x5678;
  const unsigned short zero    = 0x0000;
  const ALUOutput      output  = execute(ALUFunction::BUS_PLUS_1, allOnes, t);
  CHECK(output.word() == zero);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS+T adds without carry while the sum fits in 16 bits") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const unsigned short total  = 0x68AC;
  const ALUOutput      output = execute(ALUFunction::BUS_PLUS_T, bus, t);
  CHECK(output.word() == total);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS+T wraps around past 0xFFFF and carries out") {
  const unsigned short bus     = 0xFFFF;
  const unsigned short t       = 0x0002;
  const unsigned short wrapped = 0x0001;
  const ALUOutput      output  = execute(ALUFunction::BUS_PLUS_T, bus, t);
  CHECK(output.word() == wrapped);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS-1 decrements the bus and carries out, the 74181 sign of no borrow") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const ALUOutput      output = execute(ALUFunction::BUS_MINUS_1, bus, t);
  CHECK(output.word() == bus - 1);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS-1 of 0 wraps around to 0xFFFF with no carry, the 74181 sign of a borrow") {
  const unsigned short zero    = 0x0000;
  const unsigned short t       = 0x5678;
  const unsigned short allOnes = 0xFFFF;
  const ALUOutput      output  = execute(ALUFunction::BUS_MINUS_1, zero, t);
  CHECK(output.word() == allOnes);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS-T subtracts and carries out when T is not above the bus, the 74181 sign of no borrow") {
  const unsigned short bus        = 0x5678;
  const unsigned short t          = 0x1234;
  const unsigned short difference = 0x4444;
  const ALUOutput      output     = execute(ALUFunction::BUS_MINUS_T, bus, t);
  CHECK(output.word() == difference);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS-T wraps around with no carry when T is above the bus, the 74181 sign of a borrow") {
  const unsigned short bus     = 0x1234;
  const unsigned short t       = 0x1235;
  const unsigned short allOnes = 0xFFFF;
  const ALUOutput      output  = execute(ALUFunction::BUS_MINUS_T, bus, t);
  CHECK(output.word() == allOnes);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS-T of equal words is 0 and carries out") {
  const unsigned short same   = 0x8000;
  const unsigned short zero   = 0x0000;
  const ALUOutput      output = execute(ALUFunction::BUS_MINUS_T, same, same);
  CHECK(output.word() == zero);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS-T-1 subtracts one more and carries out when T is below the bus") {
  const unsigned short bus        = 0x5678;
  const unsigned short t          = 0x1234;
  const unsigned short difference = 0x4443;
  const ALUOutput      output     = execute(ALUFunction::BUS_MINUS_T_MINUS_1, bus, t);
  CHECK(output.word() == difference);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS-T-1 of equal words wraps around to 0xFFFF with no carry, a borrow") {
  const unsigned short same    = 0x8000;
  const unsigned short allOnes = 0xFFFF;
  const ALUOutput      output  = execute(ALUFunction::BUS_MINUS_T_MINUS_1, same, same);
  CHECK(output.word() == allOnes);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS+T+1 adds one more, with no carry while the sum fits in 16 bits") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const unsigned short total  = 0x68AD;
  const ALUOutput      output = execute(ALUFunction::BUS_PLUS_T_PLUS_1, bus, t);
  CHECK(output.word() == total);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS+T+1 carries out when the added one pushes the sum past 0xFFFF") {
  const unsigned short allOnes = 0xFFFF;
  const unsigned short zero    = 0x0000;
  const ALUOutput      output  = execute(ALUFunction::BUS_PLUS_T_PLUS_1, allOnes, zero);
  CHECK(output.word() == zero);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS+SKIP adds one to the bus when SKIP is set") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const bool           skip   = true;
  const ALUOutput      output = ALU().execute(ALUFunction::BUS_PLUS_SKIP, bus, t, skip);
  CHECK(output.word() == bus + 1);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS+SKIP passes the bus through when SKIP is clear") {
  const unsigned short bus    = 0x1234;
  const unsigned short t      = 0x5678;
  const bool           skip   = false;
  const ALUOutput      output = ALU().execute(ALUFunction::BUS_PLUS_SKIP, bus, t, skip);
  CHECK(output.word() == bus);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS+SKIP of 0xFFFF with SKIP set wraps around to 0 and carries out") {
  const unsigned short allOnes = 0xFFFF;
  const unsigned short t       = 0x5678;
  const bool           skip    = true;
  const unsigned short zero    = 0x0000;
  const ALUOutput      output  = ALU().execute(ALUFunction::BUS_PLUS_SKIP, allOnes, t, skip);
  CHECK(output.word() == zero);
  CHECK(output.carry());
}

TEST_CASE("ALU BUS.T keeps the bits set in both, as BUS AND T, with no carry") {
  const unsigned short bus    = 0xFF00;
  const unsigned short t      = 0xF0F0;
  const unsigned short bothOn = 0xF000;
  const ALUOutput      output = execute(ALUFunction::BUS_DOT_T, bus, t);
  CHECK(output.word() == bothOn);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU BUS AND NOT T keeps the bus bits that are clear in T, with no carry") {
  const unsigned short bus         = 0xFF00;
  const unsigned short t           = 0xF0F0;
  const unsigned short busOnlyBits = 0x0F00;
  const ALUOutput      output      = execute(ALUFunction::BUS_AND_NOT_T, bus, t);
  CHECK(output.word() == busOnlyBits);
  CHECK_FALSE(output.carry());
}

TEST_CASE("ALU ALUF 16B and 17B pass the bus through with no carry, for SKIP 0 and 1, as the ALU control PROM u10, always enabled, holds S=1111 M=1 at those addresses (218090A sheet 9 u10 CE' = GND; alu.a10), where the manual leaves them undefined and Interim halted and ContrAlto 2 throws") {
  const unsigned short bus          = 0x1234;
  const unsigned short t            = 0x5678;
  const ALUFunction    functions[2] = {ALUFunction::UNDEFINED_16, ALUFunction::UNDEFINED_17};
  const bool           skips[2]     = {false, true};
  for (const ALUFunction aluf : functions) {
    for (const bool skip : skips) {
      const ALUOutput output = ALU().execute(aluf, bus, t, skip);
      CHECK(output.word() == bus);
      CHECK_FALSE(output.carry());
    }
  }
}

TEST_CASE("ALU defines every ALUF but 16B and 17B, so that the processor can halt before executing them") {
  const int undefined16 = 016;
  const int functions   = 020;
  for (int aluf = 0; aluf < functions; aluf++) {
    CHECK(ALU().defines((ALUFunction) aluf) == (aluf < undefined16));
  }
}

TEST_CASE("ALU sums carry out exactly when the unbounded sum is past 0xFFFF") {
  const int largestWord = 0xFFFF;
  for (const unsigned short bus : EDGE_WORDS) {
    for (const unsigned short t : EDGE_WORDS) {
      CHECK(execute(ALUFunction::BUS_PLUS_1, bus, t).carry()        == (bus + 1 > largestWord));
      CHECK(execute(ALUFunction::BUS_PLUS_T, bus, t).carry()        == (bus + t > largestWord));
      CHECK(execute(ALUFunction::BUS_PLUS_T_PLUS_1, bus, t).carry() == (bus + t + 1 > largestWord));
    }
  }
}

TEST_CASE("ALU differences carry out exactly when the unbounded difference is not negative, the 74181 no borrow") {
  for (const unsigned short bus : EDGE_WORDS) {
    for (const unsigned short t : EDGE_WORDS) {
      CHECK(execute(ALUFunction::BUS_MINUS_1, bus, t).carry()         == (bus - 1 >= 0));
      CHECK(execute(ALUFunction::BUS_MINUS_T, bus, t).carry()         == (bus - t >= 0));
      CHECK(execute(ALUFunction::BUS_MINUS_T_MINUS_1, bus, t).carry() == (bus - t - 1 >= 0));
    }
  }
}

TEST_CASE("ALU arithmetic results are the unbounded results modulo 0x10000") {
  const int low16Bits = 0xFFFF;
  for (const unsigned short bus : EDGE_WORDS) {
    for (const unsigned short t : EDGE_WORDS) {
      CHECK(execute(ALUFunction::BUS_PLUS_1, bus, t).word()          == ((bus + 1) & low16Bits));
      CHECK(execute(ALUFunction::BUS_MINUS_1, bus, t).word()         == ((bus - 1) & low16Bits));
      CHECK(execute(ALUFunction::BUS_PLUS_T, bus, t).word()          == ((bus + t) & low16Bits));
      CHECK(execute(ALUFunction::BUS_MINUS_T, bus, t).word()         == ((bus - t) & low16Bits));
      CHECK(execute(ALUFunction::BUS_MINUS_T_MINUS_1, bus, t).word() == ((bus - t - 1) & low16Bits));
      CHECK(execute(ALUFunction::BUS_PLUS_T_PLUS_1, bus, t).word()   == ((bus + t + 1) & low16Bits));
    }
  }
}
