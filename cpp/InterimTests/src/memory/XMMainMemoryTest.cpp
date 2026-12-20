#include "doctest.h"

#include "fakes/IOAreaFake.hpp"
#include "fakes/PARTWakeupSpy.hpp"
#include "memory/HammingCode.hpp"
#include "memory/MemoryBoards.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "words/Word16.hpp"

#include <memory>


static const int  TRUE_MEMORY_WORDS = 0177000;
static const bool NORMAL            = false;
static const bool REFRESH           = true;
static const bool NOT_REFRESH       = false;
static IOAreaFake NO_DEVICES;

TEST_CASE("XMMainMemory holds zeros in every true memory location, 0 to 176777B, when it is created, as ContrAlto clears it on reset") {
  const unsigned short zero = 0;
  const XMMainMemory   memory(&NO_DEVICES);
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    CHECK(memory.read(address) == zero);
  }
}

TEST_CASE("XMMainMemory reads back the word last written at a true memory location") {
  const int            address = 0176777;
  const unsigned short word    = 0123456;
  XMMainMemory         memory(&NO_DEVICES);
  memory.write(address, word);
  CHECK(memory.read(address) == word);
}

TEST_CASE("XMMainMemory reads the I/O area, 177000B to 177777B, from the devices attached to the memory bus (manual 2.3)") {
  const int            firstIOAddress = 0177000;
  const int            lastIOAddress  = 0177777;
  const unsigned short first          = 0111111;
  const unsigned short last           = 0122222;
  IOAreaFake           devices;
  devices.write(firstIOAddress, first);
  devices.write(lastIOAddress, last);
  const XMMainMemory memory(&devices);
  CHECK(memory.read(firstIOAddress) == first);
  CHECK(memory.read(lastIOAddress) == last);
}

TEST_CASE("XMMainMemory writes the I/O area to the devices attached to the memory bus, not to true memory") {
  const int            ioAddress = 0177034;
  const unsigned short word      = 0133333;
  IOAreaFake           devices;
  XMMainMemory         memory(&devices);
  memory.write(ioAddress, word);
  CHECK(devices.read(ioAddress) == word);
}

TEST_CASE("XMMainMemory keeps the extended memory bank registers at 177740B to 177757B, one per task, and reads them back with 1s in bits 0-11, as ContrAlto 2 does (IFS relies on it), without the devices (manual 2.3 EXTENDED MEMORY)") {
  const int            emulatorBank = 0177740;
  const int            ksecBank     = 0177744;
  const unsigned short word         = 000013;
  const unsigned short readBack     = 0177773;
  const unsigned short cleared      = 0177760;
  IOAreaFake           devices;
  XMMainMemory         memory(&devices);
  CHECK(memory.read(emulatorBank) == cleared);
  memory.write(ksecBank, word);
  CHECK(memory.read(ksecBank) == readBack);
  CHECK(memory.read(emulatorBank) == cleared);
  CHECK(devices.read(ksecBank) == 0);
}

TEST_CASE("XMMainMemory maps a task's references to 4 banks of 64K by its bank register: bits 12-13 for normal references, bits 14-15 for XMAR's extended ones (manual 2.3 EXTENDED MEMORY)") {
  const int            address  = 01234;
  const int            ksecBank = 0177744;
  const unsigned short normal1  = 000004;
  const unsigned short extended = 000002;
  const unsigned short normal2  = 000010;
  const unsigned short word     = 0123456;
  const unsigned short zero     = 0;
  XMMainMemory         memory(&NO_DEVICES);
  memory.write(ksecBank, normal1 | extended);
  memory.write(address, word, Task::KSEC, false);
  CHECK(memory.read(address, Task::KSEC, false) == word);
  CHECK(memory.read(address) == zero);
  CHECK(memory.read(address, Task::KSEC, true) == zero);
  memory.write(address, word, Task::KSEC, true);
  memory.write(ksecBank, extended);
  CHECK(memory.read(address, Task::KSEC, false) == zero);
  memory.write(ksecBank, normal2);
  CHECK(memory.read(address, Task::KSEC, false) == word);
}

TEST_CASE("XMMainMemory reads and writes the I/O area, 177000B to 177777B, in the devices whatever the bank") {
  const int            ksecBank  = 0177744;
  const int            ioAddress = 0177034;
  const unsigned short word      = 0133333;
  IOAreaFake           devices;
  XMMainMemory         memory(&devices);
  memory.write(ksecBank, 017);
  memory.write(ioAddress, word, Task::KSEC, true);
  CHECK(devices.read(ioAddress) == word);
  CHECK(memory.read(ioAddress, Task::KSEC, false) == word);
}

TEST_CASE("XMMainMemory resets every extended memory bank register to 0, as booting does, and keeps the words in memory (manual 2.3 EXTENDED MEMORY; ContrAlto 2 Memory.SoftReset)") {
  const int            firstBank = 0177740;
  const int            tasks     = 16;
  const int            address   = 01234;
  const unsigned short bank1     = 000004;
  const unsigned short word      = 0123456;
  const unsigned short cleared   = 0177760;
  XMMainMemory         memory(&NO_DEVICES);
  for (int task = 0; task < tasks; task++) {
    memory.write(firstBank + task, 017);
  }
  memory.write(firstBank, bank1);
  memory.write(address, word);
  memory.bootstrap();
  for (int task = 0; task < tasks; task++) {
    CHECK(memory.read(firstBank + task) == cleared);
  }
  memory.write(firstBank, bank1);
  CHECK(memory.read(address) == word);
}

TEST_CASE("XMMainMemory reads MESR, 177025B, as all ones when no memory error has occurred: its bits are low true (manual 5.5)") {
  const int            mesr     = 0177025;
  const unsigned short noErrors = 0177777;
  const XMMainMemory   memory(&NO_DEVICES);
  CHECK(memory.read(mesr) == noErrors);
}

TEST_CASE("XMMainMemory reads MEAR, 177024B, as the address of the most recent memory reference, a shadow MAR (manual 5.5)") {
  const int            mear   = 0177024;
  const int            first  = 01234;
  const int            latest = 0176777;
  const unsigned short shadow = 0176777;
  XMMainMemory         memory(&NO_DEVICES);
  memory.reference(first, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.reference(latest, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(memory.read(mear) == shadow);
}

TEST_CASE("XMMainMemory MEAR ignores references to the I/O page and refresh references (AIM 217173G sh.13 HLATCH)") {
  const int            mear      = 0177024;
  const int            address   = 01234;
  const int            firstIO   = 0177000;
  const int            lastIO    = 0177777;
  const int            refreshed = 02345;
  const unsigned short shadow    = 01234;
  XMMainMemory         memory(&NO_DEVICES);
  memory.reference(address, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.reference(firstIO, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.reference(lastIO, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.reference(refreshed, Task::EMULATOR, NORMAL, REFRESH);
  CHECK(memory.read(mear) == shadow);
}

TEST_CASE("XMMainMemory stores check bits with every double word: fresh memory holds those of zeros, as Interim clears it, and a store writes those of the double word it completes (manual 5.5, Alto II)") {
  const int            boardWords   = 01000000;
  const int            ksecBank     = 0177744;
  const unsigned short bank2        = 000010;
  const int            even         = 01234;
  const int            odd          = 01235;
  const int            boardAddress = 0401234;
  const unsigned short evenWord     = 0123456;
  const unsigned short oddWord      = 0154321;
  const unsigned int   doubleWord   = 0123456u << 16 | 0154321u;
  XMMainMemory         memory(&NO_DEVICES);
  const MemoryBoards*  boards       = memory.boards();
  int                  freshErrors  = 0;
  for (int address = 0; address < boardWords; address++) {
    if (boards->readCheckBits(address) != HammingCode::checkBits(0)) {
      freshErrors++;
    }
  }
  CHECK(freshErrors == 0);
  memory.write(ksecBank, bank2);
  memory.write(odd, oddWord, Task::KSEC, false);
  memory.write(even, evenWord, Task::KSEC, false);
  CHECK(boards->readCheckBits(boardAddress) == HammingCode::checkBits(doubleWord));
}

static unsigned short lowTrueMESR(unsigned short storedCheckBits, bool parityError, int syndrome, int bank) {
  const int hammingCode = storedCheckBits >> 1;
  const int parityBit   = storedCheckBits & 1;
  const int mesr        = hammingCode << 10 | (parityError ? 1 : 0) << 9 | parityBit << 8 | syndrome << 2 | bank;
  return (unsigned short) (~mesr & 0177777);
}

TEST_CASE("XMMainMemory keeps the first error in MEAR and MESR until a store to MESR resets them; reading MESR does not (manual 5.5 May79, bulletin AL10)") {
  const int            mear         = 0177024;
  const int            mesr         = 0177025;
  const unsigned short noErrors     = 0177777;
  const int            failing      = 01234;
  const int            rewritten    = 02345;
  const int            fresh        = 0170000;
  const unsigned short evenWord     = 0123456;
  const unsigned short oddWord      = 0154321;
  const unsigned short bit0         = 0100000;
  const int            syndromeBit0 = 060;
  const int            bank0        = 0;
  const unsigned int   doubleWord   = 0123456u << 16 | 0154321u;
  const bool           parityError  = true;
  const bool           noParity     = false;
  const int            noSyndrome   = 0;
  XMMainMemory         memory(&NO_DEVICES);
  memory.write(failing, evenWord);
  memory.write(failing + 1, oddWord);
  memory.write(rewritten, oddWord);
  memory.reference(rewritten, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.reference(fresh, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(memory.read(mesr) == lowTrueMESR(HammingCode::checkBits(0), noParity, noSyndrome, bank0));
  memory.boards()->write(failing, evenWord ^ bit0);
  memory.reference(failing, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.reference(rewritten, Task::EMULATOR, NORMAL, NOT_REFRESH);
  const unsigned short firstError = lowTrueMESR(HammingCode::checkBits(doubleWord), parityError, syndromeBit0, bank0);
  CHECK(memory.read(mear) == failing);
  CHECK(memory.read(mesr) == firstError);
  CHECK(memory.read(mesr) == firstError);
  memory.write(mesr, 0);
  CHECK(memory.read(mesr) == noErrors);
  memory.reference(rewritten, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(memory.read(mear) == rewritten);
  memory.reference(failing, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(memory.read(mear) == failing);
  CHECK(memory.read(mesr) == firstError);
}

TEST_CASE("XMMainMemory MESR follows every reference MEAR follows while no error is held: the inverted check bits and parity bit stored with its double word and its inverted bank, ones in the error bits 6 and 8-13; a store to MESR makes it read all ones until the next reference (DIM 217174C sheet 12 A9, A20, A21, A43 clocked by HLATCH and NERROR)") {
  const int            mesr        = 0177025;
  const unsigned short noErrors    = 0177777;
  const int            ksecBank    = 0177744;
  const unsigned short bank2       = 000010;
  const int            address     = 01234;
  const int            ioAddress   = 0177034;
  const int            refreshed   = 02345;
  const unsigned short evenWord    = 0123456;
  const unsigned short oddWord     = 0154321;
  const unsigned int   doubleWord  = 0123456u << 16 | 0154321u;
  const bool           noParity    = false;
  const int            noSyndrome  = 0;
  const int            bank0       = 0;
  const int            bank2Number = 2;
  XMMainMemory         memory(&NO_DEVICES);
  memory.write(ksecBank, bank2);
  memory.write(address, evenWord, Task::KSEC, NORMAL);
  memory.write(address + 1, oddWord, Task::KSEC, NORMAL);
  memory.reference(address, Task::KSEC, NORMAL, NOT_REFRESH);
  memory.reference(ioAddress, Task::KSEC, NORMAL, NOT_REFRESH);
  memory.reference(refreshed, Task::EMULATOR, NORMAL, REFRESH);
  const unsigned short followed = lowTrueMESR(HammingCode::checkBits(doubleWord), noParity, noSyndrome, bank2Number);
  CHECK(memory.read(mesr) == followed);
  memory.write(mesr, 0);
  CHECK(memory.read(mesr) == noErrors);
  memory.reference(refreshed, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(memory.read(mesr) == lowTrueMESR(HammingCode::checkBits(0), noParity, noSyndrome, bank0));
}

TEST_CASE("XMMainMemory corrects a single-bit error on fetch when MECR[14] is one and delivers the stored word when it is zero, and never a double-bit error; MECR is write-only and reads 0 (manual 5.5; audit CM-14)") {
  const int            mecr         = 0177026;
  const unsigned short allOnes      = 0177777;
  const unsigned short noCorrection = 0177775;
  const unsigned short zero         = 0;
  const int            single       = 01234;
  const int            doubled      = 01237;
  const unsigned short word         = 0123456;
  const unsigned short bit5         = 0002000;
  const unsigned short bits5And6    = 0003000;
  const unsigned short singleError  = 0121456;
  const unsigned short doubleError  = 0120456;
  XMMainMemory         memory(&NO_DEVICES);
  memory.write(single, word);
  memory.write(doubled, word);
  memory.boards()->write(single, word ^ bit5);
  memory.boards()->write(doubled, word ^ bits5And6);
  CHECK(memory.read(single) == word);
  CHECK(memory.read(doubled) == doubleError);
  memory.write(mecr, noCorrection);
  CHECK(memory.read(single) == singleError);
  CHECK(memory.read(mecr) == zero);
  memory.write(mecr, allOnes);
  CHECK(memory.read(single) == word);
  CHECK(memory.read(mecr) == zero);
}

TEST_CASE("XMMainMemory with MECR[14] zero has no HLATCH: MEAR and MESR stop following references and a failing one latches no error and wakes no task, whatever MECR[12] and MECR[13] enable (AIM 217173E sheet 12 A58 HLATCH, NOR of ERC(10) and REFCYCLE)") {
  const int            mear      = 0177024;
  const int            mesr      = 0177025;
  const int            mecr      = 0177026;
  const unsigned short allOnes   = 0177777;
  const unsigned short noHLATCH  = 0177761;
  const int            latched   = 01234;
  const int            unlatched = 02345;
  const int            doubled   = 03456;
  const unsigned short word      = 0123456;
  const unsigned short bits5And6 = 0003000;
  PARTWakeupSpy        part;
  XMMainMemory         memory(&NO_DEVICES);
  memory.connectPARTWakeup(&part);
  memory.write(latched, word);
  memory.write(doubled, word);
  memory.boards()->write(doubled, word ^ bits5And6);
  memory.reference(latched, Task::EMULATOR, NORMAL, NOT_REFRESH);
  const unsigned short status = memory.read(mesr);
  memory.write(mecr, noHLATCH);
  memory.reference(unlatched, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(memory.read(mear) == latched);
  CHECK(memory.read(mesr) == status);
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(memory.read(mear) == latched);
  CHECK(memory.read(mesr) == status);
  CHECK(part.wakeups() == 0);
  memory.write(mecr, allOnes);
  memory.reference(unlatched, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(memory.read(mear) == unlatched);
}

TEST_CASE("XMMainMemory merges a store with the other word of the double word as a fetch would deliver it, corrected while MECR[14] is one, and writes fresh check bits for both (manual 2.3 rule c, Alto II; DIM 217174E read-modify-write)") {
  const int            mecr         = 0177026;
  const unsigned short noCorrection = 0177775;
  const int            even         = 01234;
  const int            odd          = 01235;
  const unsigned short evenWord     = 0123456;
  const unsigned short oddWord      = 0154321;
  const unsigned short storedWord   = 0111111;
  const unsigned short bit7         = 0000400;
  const unsigned short failedWord   = 0154721;
  const unsigned int   corrected    = 0111111u << 16 | 0154321u;
  const unsigned int   asStored     = 0111111u << 16 | 0154721u;
  XMMainMemory         memory(&NO_DEVICES);
  memory.write(even, evenWord);
  memory.write(odd, oddWord);
  memory.boards()->write(odd, oddWord ^ bit7);
  memory.write(even, storedWord);
  CHECK(memory.boards()->readCheckBits(even) == HammingCode::checkBits(corrected));
  memory.write(mecr, noCorrection);
  CHECK(memory.read(odd) == oddWord);
  memory.boards()->write(odd, oddWord ^ bit7);
  memory.write(even, storedWord);
  CHECK(memory.read(odd) == failedWord);
  CHECK(memory.boards()->readCheckBits(even) == HammingCode::checkBits(asStored));
}

TEST_CASE("XMMainMemory wakes PART at T4 of a reference with a single-bit error only if MECR[12] is zero and of one with a double-bit error if MECR[13] is zero (manual 5.5; AIM 217173G sheet 11 WAKEPART)") {
  const int            mesr           = 0177025;
  const int            mecr           = 0177026;
  const unsigned short allOnes        = 0177777;
  const unsigned short singleBitWakes = 0177767;
  const unsigned short doubleBitWakes = 0177773;
  const int            single         = 01234;
  const int            doubled        = 02344;
  const unsigned short word           = 0123456;
  const unsigned short bit5           = 0002000;
  const unsigned short bits5And6      = 0003000;
  PARTWakeupSpy        part;
  XMMainMemory         memory(&NO_DEVICES);
  memory.connectPARTWakeup(&part);
  memory.write(single, word);
  memory.write(doubled, word);
  memory.boards()->write(single, word ^ bit5);
  memory.boards()->write(doubled, word ^ bits5And6);
  memory.reference(single, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 0);
  memory.write(mecr, singleBitWakes);
  memory.reference(single, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(part.wakeups() == 0);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 1);
  memory.write(mecr, doubleBitWakes);
  memory.reference(single, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 1);
  memory.write(mesr, 0);
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 2);
  memory.write(mecr, allOnes);
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 2);
}

TEST_CASE("XMMainMemory with MECR[12] zero wakes PART on a double-bit error as well as on a single-bit one: the wakeup is enabled by ERC(8), or by ERC(9) with POK (AIM 217173E sheet 10 A56 and A29 WAKEPART)") {
  const int            mecr           = 0177026;
  const unsigned short singleBitWakes = 0177767;
  const int            doubled        = 02344;
  const unsigned short word           = 0123456;
  const unsigned short bits5And6      = 0003000;
  PARTWakeupSpy        part;
  XMMainMemory         memory(&NO_DEVICES);
  memory.connectPARTWakeup(&part);
  memory.write(doubled, word);
  memory.boards()->write(doubled, word ^ bits5And6);
  memory.write(mecr, singleBitWakes);
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 1);
}

TEST_CASE("XMMainMemory sets WAKEPART again at T4 of every later reference while the held error stays enabled, by its latched POK, until a store to MESR clears the error (AIM 217173E sheet 10 A29 NAND of enable, ERROR and T4; DIM 217174C sheet 12 A22 ERROR)") {
  const int            mesr           = 0177025;
  const int            mecr           = 0177026;
  const unsigned short allOnes        = 0177777;
  const unsigned short doubleBitWakes = 0177773;
  const int            good           = 01234;
  const int            single         = 02344;
  const int            doubled        = 03456;
  const unsigned short word           = 0123456;
  const unsigned short bit5           = 0002000;
  const unsigned short bits5And6      = 0003000;
  PARTWakeupSpy        part;
  XMMainMemory         memory(&NO_DEVICES);
  memory.connectPARTWakeup(&part);
  memory.write(single, word);
  memory.write(doubled, word);
  memory.boards()->write(single, word ^ bit5);
  memory.boards()->write(doubled, word ^ bits5And6);
  memory.write(mecr, doubleBitWakes);
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  memory.reference(good, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  memory.reference(single, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 3);
  memory.write(mesr, 0);
  memory.reference(single, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  memory.reference(good, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 3);
  memory.write(mesr, 0);
  memory.write(mecr, allOnes);
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 3);
  memory.write(mecr, doubleBitWakes);
  memory.reference(good, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 4);
}

TEST_CASE("XMMainMemory in test mode, MECR[11] zero, stores the complement of MECR[4-10] as the check bits of the next emulator reference after the MECR store, and of no other, while MEAR still follows it (AIM 217173E sheet 8 A53 A40 A58 TESTMODE, sheet 10 A33 TFIRST; DIAGNOSE1)") {
  const int            mear          = 0177024;
  const int            mecr          = 0177026;
  const unsigned short testMode      = 0175157;
  const unsigned short testCheckBits = 0054;
  const int            tested        = 01234;
  const int            untested      = 02344;
  const unsigned short word          = 0123456;
  const unsigned int   doubleWord    = 0123456u << 16;
  XMMainMemory         memory(&NO_DEVICES);
  const MemoryBoards*  boards        = memory.boards();
  memory.reference(mecr, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.write(mecr, testMode);
  memory.reference(untested, Task::KSEC, NORMAL, NOT_REFRESH);
  memory.write(untested, word, Task::KSEC, NORMAL);
  memory.reference(tested, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.write(tested, word);
  CHECK(memory.read(mear) == tested);
  memory.reference(untested + 2, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.write(untested + 2, word);
  CHECK(boards->readCheckBits(tested) == testCheckBits);
  CHECK(boards->readCheckBits(untested) == HammingCode::checkBits(doubleWord));
  CHECK(boards->readCheckBits(untested + 2) == HammingCode::checkBits(doubleWord));
}

TEST_CASE("XMMainMemory bootstrapping sets MECR to all ones: a single-bit or double-bit error then wakes no task, and a fetch corrects the single-bit one (manual 5.5)") {
  const int            mecr      = 0177026;
  const unsigned short allZeros  = 0;
  const int            single    = 01234;
  const int            doubled   = 02344;
  const unsigned short word      = 0123456;
  const unsigned short bit5      = 0002000;
  const unsigned short bits5And6 = 0003000;
  PARTWakeupSpy        part;
  XMMainMemory         memory(&NO_DEVICES);
  memory.connectPARTWakeup(&part);
  memory.write(single, word);
  memory.write(doubled, word);
  memory.boards()->write(single, word ^ bit5);
  memory.boards()->write(doubled, word ^ bits5And6);
  memory.write(mecr, allZeros);
  memory.bootstrap();
  memory.reference(single, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  memory.reference(doubled, Task::EMULATOR, NORMAL, NOT_REFRESH);
  memory.clockWAKEPART();
  CHECK(part.wakeups() == 0);
  CHECK(memory.read(single) == word);
}

TEST_CASE("XMMainMemory restored from a snapshot holds the words of its four banks and the bank registers of the tasks, as saved") {
  const int                           address       = 0123;
  const int                           lastAddress   = TRUE_MEMORY_WORDS - 1;
  const int                           emulatorBank  = 0177740;
  const int                           dwtBank       = 0177740 + 011;
  const int                           banks         = 4;
  const bool                          extended      = true;
  const std::unique_ptr<XMMainMemory> saved(new XMMainMemory(&NO_DEVICES));
  const std::unique_ptr<XMMainMemory> restored(new XMMainMemory(&NO_DEVICES));
  for (int bank = 0; bank < banks; bank++) {
    saved->write(emulatorBank, Word16::fromInt(bank));
    saved->write(address, Word16::fromInt(0100 + bank), Task::EMULATOR, extended);
    saved->write(lastAddress, Word16::fromInt(0200 + bank), Task::EMULATOR, extended);
  }
  saved->write(dwtBank, 016);
  SnapshotCopy::copy(*saved, restored.get());
  for (int bank = 0; bank < banks; bank++) {
    restored->write(emulatorBank, Word16::fromInt(bank));
    CHECK(restored->read(address, Task::EMULATOR, extended) == 0100 + bank);
    CHECK(restored->read(lastAddress, Task::EMULATOR, extended) == 0200 + bank);
  }
  CHECK(restored->read(dwtBank) == 0177776);
  CHECK(restored->read(address, Task::DWT, NORMAL) == 0103);
  CHECK(restored->read(address, Task::DWT, extended) == 0102);
}

TEST_CASE("XMMainMemory restored from a snapshot holds the check bits stored with each double word, so it corrects a single-bit error of a word saved with one as the saved memory does (manual 5.5)") {
  const int                           address    = 01234;
  const unsigned short                word       = 0123456;
  const unsigned int                  doubleWord = 0123456u << 16;
  const unsigned short                bit5       = 0002000;
  const std::unique_ptr<XMMainMemory> saved(new XMMainMemory(&NO_DEVICES));
  const std::unique_ptr<XMMainMemory> restored(new XMMainMemory(&NO_DEVICES));
  saved->write(address, word);
  saved->boards()->write(address, word ^ bit5);
  SnapshotCopy::copy(*saved, restored.get());
  CHECK(restored->boards()->readCheckBits(address) == HammingCode::checkBits(doubleWord));
  CHECK(restored->read(address) == word);
}

TEST_CASE("XMMainMemory restored from a snapshot keeps its memory error logic as saved: MEAR and MESR of the first error until a store to MESR, MECR and the PART wakeup it clocks next (manual 5.5)") {
  const int                           mear           = 0177024;
  const int                           mesr           = 0177025;
  const int                           mecr           = 0177026;
  const unsigned short                doubleBitWakes = 0177773;
  const unsigned short                noErrors       = 0177777;
  const int                           failing        = 01234;
  const int                           sound          = 02345;
  const unsigned short                word           = 0123456;
  const unsigned short                bits5And6      = 0003000;
  PARTWakeupSpy                       part;
  const std::unique_ptr<XMMainMemory> saved(new XMMainMemory(&NO_DEVICES));
  const std::unique_ptr<XMMainMemory> restored(new XMMainMemory(&NO_DEVICES));
  restored->connectPARTWakeup(&part);
  saved->write(mecr, doubleBitWakes);
  saved->write(failing, word);
  saved->boards()->write(failing, word ^ bits5And6);
  saved->reference(failing, Task::EMULATOR, NORMAL, NOT_REFRESH);
  SnapshotCopy::copy(*saved, restored.get());
  CHECK(restored->read(mear) == failing);
  CHECK(restored->read(mesr) == saved->read(mesr));
  CHECK(restored->read(mesr) != noErrors);
  restored->clockWAKEPART();
  CHECK(part.wakeups() == 1);
  restored->reference(sound, Task::EMULATOR, NORMAL, NOT_REFRESH);
  CHECK(restored->read(mear) == failing);
  restored->reference(failing, Task::EMULATOR, NORMAL, NOT_REFRESH);
  restored->clockWAKEPART();
  CHECK(part.wakeups() == 2);
}

TEST_CASE("XMMainMemory restored from a snapshot between a store to MECR with MECR[11] zero and the next emulator reference keeps TFIRST: that reference takes test mode and its store the complement of MECR[4-10] as check bits (AIM 217173E sheet 10 A33 TFIRST)") {
  const int                           mecr          = 0177026;
  const unsigned short                testMode      = 0175157;
  const unsigned short                testCheckBits = 0054;
  const int                           tested        = 01234;
  const unsigned short                word          = 0123456;
  const std::unique_ptr<XMMainMemory> saved(new XMMainMemory(&NO_DEVICES));
  const std::unique_ptr<XMMainMemory> restored(new XMMainMemory(&NO_DEVICES));
  saved->reference(mecr, Task::EMULATOR, NORMAL, NOT_REFRESH);
  saved->write(mecr, testMode);
  SnapshotCopy::copy(*saved, restored.get());
  restored->reference(tested, Task::EMULATOR, NORMAL, NOT_REFRESH);
  restored->write(tested, word);
  CHECK(restored->boards()->readCheckBits(tested) == testCheckBits);
}

TEST_CASE("XMMainMemory restored from a snapshot in the test mode reference keeps TESTMODE: its store writes the complement of MECR[4-10] as check bits, and the next emulator reference ends it (AIM 217173E sheet 8 A53 A40 A58 TESTMODE)") {
  const int                           mecr          = 0177026;
  const unsigned short                testMode      = 0175157;
  const unsigned short                testCheckBits = 0054;
  const int                           tested        = 01234;
  const int                           untested      = 02344;
  const unsigned short                word          = 0123456;
  const unsigned int                  doubleWord    = 0123456u << 16;
  const std::unique_ptr<XMMainMemory> saved(new XMMainMemory(&NO_DEVICES));
  const std::unique_ptr<XMMainMemory> restored(new XMMainMemory(&NO_DEVICES));
  saved->reference(mecr, Task::EMULATOR, NORMAL, NOT_REFRESH);
  saved->write(mecr, testMode);
  saved->reference(tested, Task::EMULATOR, NORMAL, NOT_REFRESH);
  SnapshotCopy::copy(*saved, restored.get());
  restored->write(tested, word);
  restored->reference(untested, Task::EMULATOR, NORMAL, NOT_REFRESH);
  restored->write(untested, word);
  CHECK(restored->boards()->readCheckBits(tested) == testCheckBits);
  CHECK(restored->boards()->readCheckBits(untested) == HammingCode::checkBits(doubleWord));
}
