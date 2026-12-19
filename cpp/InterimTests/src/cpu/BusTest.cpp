#include "doctest.h"

#include "cpu/Bus.hpp"
#include "cpu/BusSource.hpp"
#include "fakes/MouseSpy.hpp"

#include <stdexcept>


TEST_CASE("Bus BS READ_R drives the BUS with the R that RSEL selects") {
  const unsigned short r = 0x1234;
  CHECK(Bus().drive(BusSource::READ_R, r) == r);
}

TEST_CASE("Bus BS LOAD_R forces the BUS to 0, so the ALU can compute 0 or T while R is loaded") {
  const unsigned short r    = 0x1234;
  const unsigned short zero = 0;
  CHECK(Bus().drive(BusSource::LOAD_R, r) == zero);
}

TEST_CASE("Bus BS NONE drives nothing, leaving the BUS all ones (177777 octal), as the bus ANDs its sources") {
  const unsigned short r       = 0x1234;
  const unsigned short allOnes = 0177777;
  CHECK(Bus().drive(BusSource::NONE, r) == allOnes);
}

TEST_CASE("Bus UNDRIVEN is all ones (177777 octal), what a source that drives nothing leaves on the BUS, as the bus ANDs its sources") {
  const unsigned short allOnes  = 0177777;
  const unsigned short undriven = Bus::UNDRIVEN;
  CHECK(undriven == allOnes);
}

TEST_CASE("Bus BS READ_MOUSE drives BUS[12-15] with the mouse's motion and BUS[0-11] with ones: a mouse that never moves gives 177760 octal (ContrAlto 2's idle mouse)") {
  const unsigned short r         = 0x1234;
  const unsigned short idleMouse = 0177760;
  CHECK(Bus().drive(BusSource::READ_MOUSE, r) == idleMouse);
}

TEST_CASE("Bus BS READ_MOUSE drives BUS[12-15] with the MOUSE bits of the mouse connected to it, read once, and BUS[0-11] with ones") {
  const unsigned short r          = 0x1234;
  const int            xPlusOne   = 6;
  const unsigned short movedRight = 0177766;
  MouseSpy             mouse(xPlusOne);
  Bus                  bus;
  bus.connectMouse(&mouse);
  CHECK(bus.drive(BusSource::READ_MOUSE, r) == movedRight);
  CHECK(mouse.reads() == 1);
}

TEST_CASE("Bus reads its mouse only for BS READ_MOUSE, as each read of a moving mouse takes a step") {
  const unsigned short r        = 0x1234;
  const int            xPlusOne = 6;
  MouseSpy             mouse(xPlusOne);
  Bus                  bus;
  bus.connectMouse(&mouse);
  bus.drive(BusSource::READ_R, r);
  bus.drive(BusSource::LOAD_R, r);
  bus.drive(BusSource::NONE, r);
  CHECK(mouse.reads() == 0);
}

TEST_CASE("Bus refuses BS 3, 4, 5 and 7 until the task-specific sources, MD and DISP are emulated") {
  const BusSource      unemulated[] = { BusSource::TASK_SPECIFIC_3, BusSource::TASK_SPECIFIC_4, BusSource::READ_MD,
                                        BusSource::READ_DISP };
  const unsigned short r            = 0x1234;
  for (const BusSource bs : unemulated) {
    CHECK_THROWS_AS(Bus().drive(bs, r), std::logic_error);
  }
}
