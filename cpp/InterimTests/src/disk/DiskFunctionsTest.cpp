#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "disk/DiskController.hpp"
#include "disk/DiskFunctions.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/KSECFunctions.hpp"
#include "disk/KWDFunctions.hpp"
#include "fakes/DiskPackFake.hpp"
#include "microcode/Task.hpp"
#include "timing/Scheduler.hpp"


static const int BS_OFFSET = 20;
static const int F2_OFFSET = 12;

static MicroInstruction withF2(SpecialFunction2 f2) {
  return MicroInstruction((unsigned int) f2 << F2_OFFSET);
}

static MicroInstruction withBS(BusSource bs) {
  return MicroInstruction((unsigned int) bs << BS_OFFSET);
}

TEST_CASE("DiskFunctions names the disk tasks' task-specific functions with their codes of manual 6.1 and appendix A") {
  CHECK((int) DiskFunctions::STROBE     == 011);
  CHECK((int) DiskFunctions::LOAD_KSTAT == 012);
  CHECK((int) DiskFunctions::INCRECNO   == 013);
  CHECK((int) DiskFunctions::CLRSTAT    == 014);
  CHECK((int) DiskFunctions::LOAD_KCOMM == 015);
  CHECK((int) DiskFunctions::LOAD_KADR  == 016);
  CHECK((int) DiskFunctions::LOAD_KDATA == 017);
  CHECK((int) DiskFunctions::INIT       == 010);
  CHECK((int) DiskFunctions::RWC        == 011);
  CHECK((int) DiskFunctions::RECNO      == 012);
  CHECK((int) DiskFunctions::XFRDAT     == 013);
  CHECK((int) DiskFunctions::SWRNRDY    == 014);
  CHECK((int) DiskFunctions::NFER       == 015);
  CHECK((int) DiskFunctions::STROBON    == 016);
  CHECK((int) DiskFunctions::READ_KSTAT == 3);
  CHECK((int) DiskFunctions::READ_KDATA == 4);
}

TEST_CASE("KSECFunctions puts KSTAT on the BUS for _KSTAT (BS 3)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  KSECFunctions   functions(&controller);
  controller.reset();
  scheduler.cycle();
  Registers       registers;
  CHECK(functions.executeBS(withBS(DiskFunctions::READ_KSTAT), &registers) == controller.kstat());
}

TEST_CASE("KWDFunctions puts the disk input data register on the BUS for _KDATA (BS 4)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  KWDFunctions    functions(&controller);
  Registers       registers;
  CHECK(functions.executeBS(withBS(DiskFunctions::READ_KDATA), &registers) == controller.kdata());
}

TEST_CASE("DiskFunctions executes the disk F1s on the controller: KDATA_, KADR_, KCOMM_, STROBE, CLRSTAT, KSTAT_ and INCRECNO (manual 6.1)") {
  const unsigned short cylinder2    = 2 << 3;
  const unsigned short sendadr      = 022000;
  const unsigned short readLabel    = 0;
  const unsigned short idleError    = 013;
  const unsigned short lowBits      = 017;
  const unsigned short seekFail     = 0200;
  const int            labelRecno   = 2;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  KSECFunctions        functions(&controller);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  functions.executeF1(DiskFunctions::LOAD_KDATA, cylinder2);
  functions.executeF1(DiskFunctions::LOAD_KADR, readLabel);
  functions.executeF1(DiskFunctions::LOAD_KCOMM, sendadr);
  CHECK(controller.wdinit());
  functions.executeF1(DiskFunctions::STROBE, 0);
  CHECK(controller.strobon());
  functions.executeF1(DiskFunctions::INCRECNO, 0);
  CHECK(controller.recno() == labelRecno);
  functions.executeF1(DiskFunctions::LOAD_KSTAT, lowBits);
  CHECK((controller.kstat() & lowBits) == idleError);
  controller.loadKDATA(0377 << 3);
  controller.strobe();
  CHECK((controller.kstat() & seekFail) == seekFail);
  functions.executeF1(DiskFunctions::CLRSTAT, 0);
  CHECK((controller.kstat() & seekFail) == 0);
}

TEST_CASE("KSECFunctions ORs onto NEXT the disk conditions of its F2s: INIT 0, RWC, RECNO, XFRDAT, SWRNRDY, NFER and STROBON (manual 6.1)") {
  const unsigned short checkHeaderNoTransfer = 0102;
  const int            none                  = 0;
  const int            one                   = 1;
  const int            check                 = 2;
  const int            labelRecno            = 2;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  KSECFunctions        functions(&controller);
  Registers            registers;
  controller.loadKCOMM(020000);
  controller.loadKADR(checkHeaderNoTransfer);
  CHECK(functions.executeF2(withF2(DiskFunctions::INIT), 0, &registers)    == none);
  CHECK(functions.executeF2(withF2(DiskFunctions::RWC), 0, &registers)     == check);
  CHECK(functions.executeF2(withF2(DiskFunctions::XFRDAT), 0, &registers)  == none);
  CHECK(functions.executeF2(withF2(DiskFunctions::SWRNRDY), 0, &registers) == one);
  CHECK(functions.executeF2(withF2(DiskFunctions::NFER), 0, &registers)    == none);
  CHECK(functions.executeF2(withF2(DiskFunctions::STROBON), 0, &registers) == none);
  controller.increcno();
  CHECK(functions.executeF2(withF2(DiskFunctions::RECNO), 0, &registers)   == labelRecno);
}

TEST_CASE("KWDFunctions ORs 37B onto NEXT with every disk F2 while WDINIT, the INIT of the word task (manual 6.1, ContrAlto 2 from the schematics)") {
  const unsigned short wdinhib  = 020000;
  const unsigned short write    = 0200;
  const int            init     = 037;
  const int            rwcWrite = 3;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  KWDFunctions         functions(&controller);
  Registers            registers;
  controller.loadKADR(write);
  CHECK(functions.executeF2(withF2(DiskFunctions::RWC), 0, &registers)  == rwcWrite);
  controller.loadKCOMM(wdinhib);
  CHECK(functions.executeF2(withF2(DiskFunctions::INIT), 0, &registers) == init);
  CHECK(functions.executeF2(withF2(DiskFunctions::RWC), 0, &registers)  == init);
}

TEST_CASE("KSECFunctions BLOCK removes KSEC's wakeup, KWDFunctions BLOCK KWD's and resets WDINIT once KCOMM_ has cleared WDINHIB (216389H sheet 12 A53 section 2)") {
  const unsigned short wdinhib = 020000;
  const unsigned short wdallow = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  KSECFunctions        ksec(&controller);
  KWDFunctions         kwd(&controller);
  wakeups.assertWakeup(Task::KSEC);
  controller.loadKCOMM(wdinhib);
  controller.loadKCOMM(wdallow);
  wakeups.assertWakeup(Task::KWD);
  kwd.block();
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
  CHECK_FALSE(controller.wdinit());
  ksec.block();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("KSECFunctions leaves SECLATE running when the processor switches to KSEC, as the one-shot A31 section 1 has CLR' tied high and STSKENA drops only at BLOCK.STSKACT (216389H sheet 16 A31, A33, A22 section 2): KSEC switched to but not BLOCKed gets DATALATE at the end of cycle 506 (Interim 62af764: never, the window cancelled at switch-to)") {
  const int            seclateCycle = 506;
  const unsigned short dataLate     = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  KSECFunctions        functions(&controller);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  functions.switchedTo();
  for (int cycle = 1; cycle < seclateCycle; cycle++) {
    scheduler.cycle();
  }
  CHECK((controller.kstat() & dataLate) == dataLate);
}

static unsigned int instructionWord(BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2) {
  return ((unsigned int) bs << 20) | ((unsigned int) f1 << 16) | ((unsigned int) f2 << 12);
}

TEST_CASE("DiskFunctions runs F1 10B and F2 17B, which the disk tasks do not define, as no function, as the F1 decoder 3205 A3 leaves output 10 unconnected and the F2 condition multiplexer 8231 A49 has I7 tied to GND (216389H sheet 17 A3, sheet 15 A49; appendix A), where Interim halted: F1 10B leaves KSTAT as it was, F2 17B ORs nothing onto NEXT") {
  const unsigned short checkHeaderNoTransfer = 0102;
  const int            none                  = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  KSECFunctions        functions(&controller);
  Registers            registers;
  controller.loadKCOMM(020000);
  controller.loadKADR(checkHeaderNoTransfer);
  const unsigned short kstat = controller.kstat();
  CHECK(functions.isEmulated(MicroInstruction(instructionWord(DiskFunctions::READ_KDATA, DiskFunctions::LOAD_KDATA, DiskFunctions::STROBON))));
  CHECK(functions.isEmulated(MicroInstruction(instructionWord(DiskFunctions::READ_KSTAT, SpecialFunction1::BLOCK, DiskFunctions::INIT))));
  CHECK(functions.isEmulated(MicroInstruction(instructionWord(BusSource::READ_R, SpecialFunction1::TASK_SPECIFIC_10, SpecialFunction2::NONE))));
  CHECK(functions.isEmulated(MicroInstruction(instructionWord(BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17))));
  functions.executeF1(SpecialFunction1::TASK_SPECIFIC_10, 0177777);
  CHECK(controller.kstat() == kstat);
  CHECK(functions.executeF2(withF2(SpecialFunction2::TASK_SPECIFIC_17), 0, &registers) == none);
}
