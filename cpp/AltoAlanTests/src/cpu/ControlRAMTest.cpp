#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"


TEST_CASE("ControlRAM decodes the manual 8.3 example L_MD, TASK, :LOCA written as 132B high and 100325B low: F1, F2 and LOAD L have their high-order bit inverted") {
  const unsigned short high = 0132;
  const unsigned short low  = 0100325;
  const int            loca = 0325;
  ControlRAM           ram;
  ram.write(high, low);
  const MicroInstruction& instruction = ram.read(0);
  CHECK(instruction.rsel() == 0);
  CHECK(instruction.bs()   == BusSource::READ_MD);
  CHECK(instruction.f1()   == SpecialFunction1::TASK);
  CHECK(instruction.f2()   == SpecialFunction2::NONE);
  CHECK_FALSE(instruction.loadT());
  CHECK(instruction.loadL());
  CHECK(instruction.next() == loca);
}
