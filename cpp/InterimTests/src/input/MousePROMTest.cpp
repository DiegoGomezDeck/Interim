#include "doctest.h"

#include "input/MousePROM.hpp"


static const int NO_MOTION = 0;
static const int Y_MINUS   = 1;
static const int Y_PLUS    = 2;
static const int X_MINUS   = 3;
static const int X_PLUS    = 6;

TEST_CASE("MousePROM reads 0, no motion, at every address where the lines did not change since the previous read: MADR.A32 A1, A3, A5, A7 latch A0, A2, A4, A6 (217173G AIM sheet 9, u32a, u45a, u47a)") {
  const int unchanged[] = { 0, 0003, 0014, 0063, 0360, 0377 };
  for (const int address : unchanged) {
    CHECK(MousePROM::read(address) == NO_MOTION);
  }
}

TEST_CASE("MousePROM reads 1 and 2 for a quadrature edge of A0 and A2 one way and the other, the Y moves MRT dispatches to TX6 and TX3 (MADR.A32 dump 001, 004; AltoIICode3.mu), as ContrAlto 2 hands out Y moves") {
  CHECK(MousePROM::read(0001) == Y_MINUS);
  CHECK(MousePROM::read(0007) == Y_MINUS);
  CHECK(MousePROM::read(0016) == Y_MINUS);
  CHECK(MousePROM::read(0010) == Y_MINUS);
  CHECK(MousePROM::read(0004) == Y_PLUS);
  CHECK(MousePROM::read(0002) == Y_PLUS);
}

TEST_CASE("MousePROM reads 3 and 6 for a quadrature edge of A4 and A6 one way and the other, the X moves MRT dispatches to TX2 and TX1 (MADR.A32 dump 020, 100; AltoIICode3.mu)") {
  CHECK(MousePROM::read(0020) == X_MINUS);
  CHECK(MousePROM::read(0160) == X_MINUS);
  CHECK(MousePROM::read(0100) == X_PLUS);
  CHECK(MousePROM::read(0040) == X_PLUS);
}

TEST_CASE("MousePROM reads 0 when both lines of an axis changed since the previous read, a count the hardware loses (MADR.A32 dump 005, 120)") {
  CHECK(MousePROM::read(0005) == NO_MOTION);
  CHECK(MousePROM::read(0120) == NO_MOTION);
}

TEST_CASE("MousePROM reads 4, 5, 7 and 8 when both axes changed since the previous read, the diagonal moves MRT dispatches to TX8, TX5, TX7 and TX4 (MADR.A32 dump 021, 024, 101, 104; AltoIICode3.mu), which ContrAlto 2 never hands out") {
  CHECK(MousePROM::read(0021) == 4);
  CHECK(MousePROM::read(0024) == 5);
  CHECK(MousePROM::read(0101) == 7);
  CHECK(MousePROM::read(0104) == 8);
}
