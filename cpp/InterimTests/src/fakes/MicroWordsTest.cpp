#include "doctest.h"

#include "cpu/MicroInstruction.hpp"
#include "fakes/MicroWords.hpp"


TEST_CASE("MicroWords puts each field where MicroInstruction reads it (manual 2.3)") {
  const MicroInstruction instruction(MicroWords::rsel(025) | MicroWords::aluf(ALUFunction::BUS_AND_NOT_T) | MicroWords::bs(BusSource::READ_MD) |
                                     MicroWords::f1(SpecialFunction1::L_LCY_8) | MicroWords::f2(SpecialFunction2::ALUCY) | MicroWords::LOAD_T | MicroWords::next(01234));
  CHECK(instruction.rsel() == 025);
  CHECK(instruction.aluf() == ALUFunction::BUS_AND_NOT_T);
  CHECK(instruction.bs() == BusSource::READ_MD);
  CHECK(instruction.f1() == SpecialFunction1::L_LCY_8);
  CHECK(instruction.f2() == SpecialFunction2::ALUCY);
  CHECK(instruction.loadT());
  CHECK_FALSE(instruction.loadL());
  CHECK(instruction.next() == 01234);
  CHECK(MicroInstruction(MicroWords::LOAD_L).loadL());
}
