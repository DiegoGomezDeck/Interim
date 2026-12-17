#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"

#include <stdexcept>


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

TEST_CASE("ControlRAM writes the word addressed by ALU output bits 6-15, the control RAM address register (manual 8.2)") {
  const unsigned short high       = 0132;
  const unsigned short low        = 0100325;
  const int            loca       = 0325;
  const int            address    = 01777;
  const unsigned short ramAddress = 01777;
  ControlRAM           ram;
  ram.loadAddress(ramAddress);
  ram.write(high, low);
  CHECK(ram.read(address).next() == loca);
  CHECK(ram.read(0).next() == 0);
}

TEST_CASE("ControlRAM reads the low-order half of the addressed word when HALFSEL, ALU output bit 5, is 0, and the high-order half when it is 1 (manual 8.2)") {
  const unsigned short high        = 0132;
  const unsigned short low         = 0100325;
  const unsigned short lowAddress  = 01777;
  const unsigned short highAddress = 03777;
  ControlRAM           ram;
  ram.loadAddress(lowAddress);
  ram.write(high, low);
  CHECK(ram.readHalfword() == low);
  ram.loadAddress(highAddress);
  CHECK(ram.readHalfword() == high);
}

TEST_CASE("ControlRAM starts with words of zeros in the microinstruction representation, as ContrAlto 2 does, so it reads back with F1, F2 and LOAD L high-order bits set") {
  const unsigned short f1HighOrderBit = 010;
  const unsigned short f2AndLoadLBits = 0102000;
  const unsigned short lowAddress     = 0;
  const unsigned short highAddress    = 02000;
  ControlRAM           ram;
  CHECK(ram.read(0).next() == 0);
  CHECK(ram.read(0).f1() == SpecialFunction1::NONE);
  ram.loadAddress(lowAddress);
  CHECK(ram.readHalfword() == f2AndLoadLBits);
  ram.loadAddress(highAddress);
  CHECK(ram.readHalfword() == f1HighOrderBit);
}

TEST_CASE("ControlRAM ignores a write when RAM/ROM, ALU output bit 4, selects the control ROM, which cannot be written, as ContrAlto 2 does (manual 8.2)") {
  const unsigned short high       = 0132;
  const unsigned short low        = 0100325;
  const unsigned short romAddress = 04000;
  ControlRAM           ram;
  ram.loadAddress(romAddress);
  ram.write(high, low);
  CHECK(ram.read(0).f1() == SpecialFunction1::NONE);
}

TEST_CASE("ControlRAM refuses to read the control ROM, selected by ALU output bit 4: the ROM is addressed by the MPC instead (manual 8.8 caveat 2), which ContrAlto 2 does not emulate either") {
  const unsigned short romAddress = 04000;
  ControlRAM           ram;
  ram.loadAddress(romAddress);
  CHECK_THROWS_AS(ram.readHalfword(), std::logic_error);
}

TEST_CASE("ControlRAM ignores BANKSEL, ALU output bits 2-3, which selects a RAM bank only in the 3K RAM configuration (manual 8.2)") {
  const unsigned short high        = 0132;
  const unsigned short low         = 0100325;
  const int            loca        = 0325;
  const unsigned short ram2Address = 020000;
  ControlRAM           ram;
  ram.loadAddress(ram2Address);
  ram.write(high, low);
  CHECK(ram.read(0).next() == loca);
}
