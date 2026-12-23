#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "fakes/ControlMemoryConfigurationSpy.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const OneKRAMConfiguration   ONE_K_RAM;
static const ThreeKRAMConfiguration THREE_K_RAM;
static const ControlRAM             ROM0(&ONE_K_RAM);
static const int                    MPC = 0;

TEST_CASE("ControlRAM decodes the manual 8.3 example L_MD, TASK, :LOCA written as 132B high and 100325B low: F1, F2 and LOAD L have their high-order bit inverted") {
  const unsigned short high = 0132;
  const unsigned short low  = 0100325;
  const int            loca = 0325;
  ControlRAM           ram(&ONE_K_RAM);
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
  ControlRAM           ram(&ONE_K_RAM);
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
  ControlRAM           ram(&ONE_K_RAM);
  ram.loadAddress(lowAddress);
  ram.write(high, low);
  CHECK(ram.readHalfword(&ROM0, MPC) == low);
  ram.loadAddress(highAddress);
  CHECK(ram.readHalfword(&ROM0, MPC) == high);
}

TEST_CASE("ControlRAM starts with words of zeros in the microinstruction representation, as ContrAlto 2 does, so it reads back with F1, F2 and LOAD L high-order bits set") {
  const unsigned short f1HighOrderBit = 010;
  const unsigned short f2AndLoadLBits = 0102000;
  const unsigned short lowAddress     = 0;
  const unsigned short highAddress    = 02000;
  ControlRAM           ram(&ONE_K_RAM);
  CHECK(ram.read(0).next() == 0);
  CHECK(ram.read(0).f1() == SpecialFunction1::NONE);
  ram.loadAddress(lowAddress);
  CHECK(ram.readHalfword(&ROM0, MPC) == f2AndLoadLBits);
  ram.loadAddress(highAddress);
  CHECK(ram.readHalfword(&ROM0, MPC) == f1HighOrderBit);
}

TEST_CASE("ControlRAM ignores a write when RAM/ROM, ALU output bit 4, selects the control ROM, which cannot be written, as ContrAlto 2 does (manual 8.2)") {
  const unsigned short high       = 0132;
  const unsigned short low        = 0100325;
  const unsigned short romAddress = 04000;
  ControlRAM           ram(&ONE_K_RAM);
  ram.loadAddress(romAddress);
  ram.write(high, low);
  CHECK(ram.read(0).f1() == SpecialFunction1::NONE);
}

TEST_CASE("ControlRAM reads, when RAM/ROM, ALU output bit 4, selects the control ROM, the HALFSEL half of the ROM0 word at the MPC, the address of the microinstruction the read takes place in: the ROM gets its address only from the MPC, so bits 6-15 do not count (manual 8.2, 8.8 caveat 2)") {
  const unsigned short high           = 0132;
  const unsigned short low            = 0100325;
  const int            mpc            = 0525;
  const unsigned short romLowAddress  = 04777;
  const unsigned short romHighAddress = 06000;
  ControlRAM           rom0(&ONE_K_RAM);
  ControlRAM           ram(&ONE_K_RAM);
  rom0.loadAddress(mpc);
  rom0.write(high, low);
  ram.loadAddress(romLowAddress);
  CHECK(ram.readHalfword(&rom0, mpc) == low);
  ram.loadAddress(romHighAddress);
  CHECK(ram.readHalfword(&rom0, mpc) == high);
}

TEST_CASE("ControlRAM ignores BANKSEL, ALU output bits 2-3, in the 1K RAM configuration: it selects a RAM bank only in the 3K RAM configuration (manual 8.2)") {
  const unsigned short high        = 0132;
  const unsigned short low         = 0100325;
  const int            loca        = 0325;
  const unsigned short ram2Address = 020000;
  ControlRAM           ram(&ONE_K_RAM);
  ram.loadAddress(ram2Address);
  ram.write(high, low);
  CHECK(ram.read(0).next() == loca);
}

TEST_CASE("ControlRAM in the 3K RAM configuration writes and reads the RAM bank that BANKSEL, ALU output bits 2-3, selects: 0 RAM0, 1 RAM1, 2 RAM2; MicroInstructionBanks reads bank n's words from n times 1024 on (manual 8.2)") {
  const unsigned short high        = 0132;
  const unsigned short ram0Low     = 0100100;
  const unsigned short ram1Low     = 0100101;
  const unsigned short ram2Low     = 0100102;
  const int            ram0Next    = 0100;
  const int            ram1Next    = 0101;
  const int            ram2Next    = 0102;
  const unsigned short ram0Address = 000123;
  const unsigned short ram1Address = 010123;
  const unsigned short ram2Address = 020123;
  const int            word        = 0123;
  const int            bankWords   = 02000;
  ControlRAM           ram(&THREE_K_RAM);
  ram.loadAddress(ram0Address);
  ram.write(high, ram0Low);
  ram.loadAddress(ram1Address);
  ram.write(high, ram1Low);
  ram.loadAddress(ram2Address);
  ram.write(high, ram2Low);
  CHECK(ram.read(word).next()                 == ram0Next);
  CHECK(ram.read(bankWords + word).next()     == ram1Next);
  CHECK(ram.read(2 * bankWords + word).next() == ram2Next);
  ram.loadAddress(ram1Address);
  CHECK(ram.readHalfword(&ROM0, MPC) == ram1Low);
  ram.loadAddress(ram0Address);
  CHECK(ram.readHalfword(&ROM0, MPC) == ram0Low);
}

TEST_CASE("ControlRAM in the 3K RAM configuration reads a word by its RAM bank and its address in the bank, as SWMODE leaves a task in RAM0, RAM1 or RAM2 (manual 8.2, 8.4)") {
  const unsigned short high        = 0132;
  const unsigned short ram0Low     = 0100100;
  const unsigned short ram1Low     = 0100101;
  const unsigned short ram2Low     = 0100102;
  const int            ram0Next    = 0100;
  const int            ram1Next    = 0101;
  const int            ram2Next    = 0102;
  const unsigned short ram0Address = 000123;
  const unsigned short ram1Address = 010123;
  const unsigned short ram2Address = 020123;
  const int            word        = 0123;
  ControlRAM           ram(&THREE_K_RAM);
  ram.loadAddress(ram0Address);
  ram.write(high, ram0Low);
  ram.loadAddress(ram1Address);
  ram.write(high, ram1Low);
  ram.loadAddress(ram2Address);
  ram.write(high, ram2Low);
  CHECK(ram.read(MicroInstructionBank::RAM0, word).next() == ram0Next);
  CHECK(ram.read(MicroInstructionBank::RAM1, word).next() == ram1Next);
  CHECK(ram.read(MicroInstructionBank::RAM2, word).next() == ram2Next);
}

TEST_CASE("ControlRAM in the 3K RAM configuration writes and reads with BANKSEL 3 the RAM2 words BANKSEL 2 addresses, as the 4K RAM's two high address lines decode BANKSEL(0-1), latched in a47, to CRBAD(00) = BANKSEL(0) OR NOT BANKSEL(1) and CRBAD(01) = BANKSEL(0) OR BANKSEL(1), both 1 for BANKSEL 2 and 3 (217812E sheet 11 a47, a45e, a57b-d, a48; sheet 12), where the manual 8.2 leaves BANKSEL 3 undefined and ContrAlto 2 cannot address it") {
  const unsigned short high        = 0132;
  const unsigned short ram2Low     = 0100102;
  const unsigned short bank3Low    = 0100103;
  const int            ram2Next    = 0102;
  const int            bank3Next   = 0103;
  const unsigned short ram2Address = 020123;
  const unsigned short bankSel3    = 030123;
  const int            word        = 0123;
  ControlRAM           ram(&THREE_K_RAM);
  ram.loadAddress(ram2Address);
  ram.write(high, ram2Low);
  ram.loadAddress(bankSel3);
  CHECK(ram.readHalfword(&ROM0, MPC) == ram2Low);
  CHECK(ram.read(MicroInstructionBank::RAM2, word).next() == ram2Next);
  ram.write(high, bank3Low);
  CHECK(ram.read(MicroInstructionBank::RAM2, word).next() == bank3Next);
}

TEST_CASE("ControlRAM decodes the address of its address register only when RDRAM or WRTRAM uses it, as every load of T loads the register and few are followed by one of them (manual 8.2)") {
  const unsigned short          ramAddress = 01777;
  ControlMemoryConfigurationSpy configuration;
  ControlRAM                    ram(&configuration);
  ram.loadAddress(ramAddress);
  ram.loadAddress(ramAddress);
  CHECK(configuration.bankselDecodings() == 0);
  ram.readHalfword(&ROM0, MPC);
  CHECK(configuration.bankselDecodings() == 1);
}

TEST_CASE("ControlRAM restored from a snapshot with its address register selecting the control ROM reads the ROM0 word at the MPC, the half that HALFSEL selected, as saved (manual 8.2)") {
  const unsigned short high           = 0132;
  const unsigned short low            = 0100325;
  const int            mpc            = 0525;
  const unsigned short romHighAddress = 06000;
  ControlRAM           rom0(&ONE_K_RAM);
  ControlRAM           saved(&ONE_K_RAM);
  ControlRAM           restored(&ONE_K_RAM);
  rom0.loadAddress(mpc);
  rom0.write(high, low);
  saved.loadAddress(romHighAddress);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.readHalfword(&rom0, mpc) == high);
}

TEST_CASE("ControlRAM restored from a snapshot holds the words of its three banks, decoded, and the address, bank and half RDRAM reads, as saved") {
  const unsigned short high            = 0132;
  const unsigned short low             = 0100325;
  const unsigned short ram2Address     = 020123;
  const unsigned short ram2HighAddress = 022123;
  const int            ram2Word        = 2 * 02000 + 0123;
  const int            words           = 3 * 02000;
  ControlRAM           saved(&THREE_K_RAM);
  saved.loadAddress(ram2Address);
  saved.write(high, low);
  saved.loadAddress(ram2HighAddress);
  ControlRAM restored(&THREE_K_RAM);
  SnapshotCopy::copy(saved, &restored);
  for (int address = 0; address < words; address++) {
    CHECK(restored.read(address).word() == saved.read(address).word());
  }
  CHECK(restored.read(ram2Word).next() == 0325);
  CHECK(restored.readHalfword(&ROM0, MPC) == high);
}
