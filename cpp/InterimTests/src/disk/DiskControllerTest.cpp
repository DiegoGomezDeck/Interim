#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "disk/DiskController.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/KSECFunctions.hpp"
#include "fakes/DiskPackFake.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/ScheduledEvents.hpp"
#include "timing/Scheduler.hpp"

#include <stddef.h>


TEST_CASE("DiskController reset wakes KSEC before any sector pulse, as RESET' sets STSKENA, the sector task's wakeup flip-flop 22b (schematic as SALTO disk.c and MAME a2disk.cpp give it), so KSEC's code at 4 clears KBLK before the emulator's boot sets it (AltoIICode3.mu KSEC, DiskBoot)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  controller.reset();
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
}

TEST_CASE("DiskController's first sector pulse comes at the end of the first cycle: it wakes KSEC, and KSTAT shows sector 1, S[4-7] all ones and, with no pack, not ready (ContrAlto 2: KSTAT 17440B after 1 cycle)") {
  const unsigned short sector1NotReady = 017440;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.reset();
  scheduler.cycle();
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
  CHECK(controller.kstat() == sector1NotReady);
}

TEST_CASE("DiskController's sector pulse shows the drive ready when a pack is loaded in drive 0 (ContrAlto 2: KSTAT 17400B after 1 cycle)") {
  const unsigned short sector1 = 017400;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  CHECK(controller.kstat() == sector1);
}

static int sectorOf(const DiskController& controller) {
  const int sectorShift = 12;
  return controller.kstat() >> sectorShift;
}

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

static const int KSEC_WAKEUP_CYCLE = 3;

TEST_CASE("DiskController wakes KSEC 2 cycles after the cycle its sector mark falls in, as the mark sets A21 section 1 and three SYSCLKB' edges carry it through A21 section 2, A22 section 1 and A22 section 2 to STSKENA, 2 to 3 cycles after the mark (216389H sheet 16 A21, A22): the first mark falls in cycle 1 and KSEC wakes at the end of cycle 3, where ContrAlto 2 wakes it at the end of cycle 1") {
  const int       wakeupCycle = 3;
  DiskPackFake    pack;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.blockKSEC();
  run(scheduler, wakeupCycle - 1);
  CHECK_FALSE(wakeups.hasWakeup(Task::KSEC));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KSEC));
}

TEST_CASE("DiskController's next sector pulse follows the fixed 3333333 ns sector period of the drive, timed by its own clock against microcycles of 170.068 ns (216339G sheet 14): sector 2 at the end of cycle 19600, sector 3 at the end of cycle 39200, where Interim's microcycles of 170 ns gave 19608 and 39216, and ContrAlto 2's 19610 and 39219") {
  const int            sector2Cycle = 19600;
  const int            sector3Cycle = 39200;
  const int            sector1      = 1;
  const int            sector2      = 2;
  const int            sector3      = 3;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.reset();
  run(scheduler, sector2Cycle - 1);
  CHECK(sectorOf(controller) == sector1);
  scheduler.cycle();
  CHECK(sectorOf(controller) == sector2);
  run(scheduler, sector3Cycle - sector2Cycle - 1);
  CHECK(sectorOf(controller) == sector2);
  scheduler.cycle();
  CHECK(sectorOf(controller) == sector3);
}

TEST_CASE("DiskController's sector pulses keep the drive's fixed sector period, 12 sectors in 40 ms as manual §6.0 gives it, whatever the rounding of word times to cycles: the 120th pulse after the first lands in cycle 2352000, on the 3.333 ms grid") {
  const int       pulse120Cycle = 2352000;
  const int       sector0       = 0;
  const int       sector1       = 1;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  controller.reset();
  run(scheduler, pulse120Cycle - 1);
  CHECK(sectorOf(controller) == sector0);
  scheduler.cycle();
  CHECK(sectorOf(controller) == sector1);
}

TEST_CASE("DiskController with a Diablo 44 pack, 406 cylinders, in the selected drive gives its sector pulses every 25/12 ms, the 12 sectors of its 25 ms rotation (Alto Hardware Manual Fig. 7; Alto OS Manual Table 2.2; Diablo 81603 Table 1-1, 2400 rpm): sector 2 at the end of cycle 12250, sector 3 at the end of cycle 24500, where a Diablo 31's come at 19600 and 39200, as ContrAlto 2 runs every pack") {
  const int            diablo44Cylinders = 406;
  const int            sector2Cycle      = 12250;
  const int            sector3Cycle      = 24500;
  const int            sector1           = 1;
  const int            sector2           = 2;
  const int            sector3           = 3;
  DiskPackFake         pack(diablo44Cylinders);
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, sector2Cycle - 1);
  CHECK(sectorOf(controller) == sector1);
  scheduler.cycle();
  CHECK(sectorOf(controller) == sector2);
  run(scheduler, sector3Cycle - sector2Cycle - 1);
  CHECK(sectorOf(controller) == sector2);
  scheduler.cycle();
  CHECK(sectorOf(controller) == sector3);
}

TEST_CASE("DiskController given a Diablo 44 pack after its reset, as a host loads the packs of a run into an Alto it has built, takes the Model 44's timing from the second sector pulse on, which ends the Diablo 31's words then still to come: sector 3 at the end of cycle 31850, 3333333 + 2083333 ns") {
  const int            diablo44Cylinders = 406;
  const int            sector3Cycle      = 31850;
  const int            sector2           = 2;
  const int            sector3           = 3;
  DiskPackFake         pack(diablo44Cylinders);
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.reset();
  scheduler.cycle();
  controller.loadPack(DiskUnit::DP0, &pack);
  run(scheduler, sector3Cycle - 2);
  CHECK(sectorOf(controller) == sector2);
  scheduler.cycle();
  CHECK(sectorOf(controller) == sector3);
}

TEST_CASE("DiskController switched by KADR_ from a Diablo 44 in DP0 to an empty DP1 within a sector, as the Alto OS looks for a second drive, starts the words over at the next sector pulse, sector 2 at the end of cycle 12250, and from there keeps the empty drive's Diablo 31 timing: sector 3 at the end of cycle 31850, 2083333 + 3333333 ns") {
  const int            diablo44Cylinders = 406;
  const unsigned short a14               = 02;
  const unsigned short transferNow       = 04000;
  const int            switchCycle       = 1000;
  const int            sector3Cycle      = 31850;
  const int            sector2           = 2;
  const int            sector3           = 3;
  DiskPackFake         pack(diablo44Cylinders);
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, switchCycle);
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  run(scheduler, sector3Cycle - switchCycle - 2);
  CHECK(sectorOf(controller) == sector2);
  scheduler.cycle();
  CHECK(sectorOf(controller) == sector3);
}

TEST_CASE("DiskController sets KSTAT's DATALATE (S[11]) 86 us after a sector pulse when KSEC has not run: SECLATE, ContrAlto 2's 74123 delay counted from the fixed sector period: with a pack in DP0, KSTAT 17420B after cycle 506, diverging from ContrAlto 2's cycle 507") {
  const int            seclateCycle = 506;
  const unsigned short dataLate     = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, seclateCycle - 1);
  CHECK((controller.kstat() & dataLate) == 0);
  scheduler.cycle();
  CHECK((controller.kstat() & dataLate) == dataLate);
}

TEST_CASE("DiskController keeps DATALATE clear when KSEC BLOCKs within 86 us of the sector mark, as BLOCK.STSKACT clears STSKENA before SECLATE ends and SEQERR is STSKENA.SECLATE (216389H sheet 16 A33, A22 section 2; sheet 17 A42, A54)") {
  const int            seclateCycle = 506;
  const unsigned short dataLate     = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  run(scheduler, seclateCycle - 2);
  controller.blockKSEC();
  scheduler.cycle();
  CHECK((controller.kstat() & dataLate) == 0);
}

TEST_CASE("DiskController sets DATALATE when KSEC has not BLOCKed by the end of SECLATE, whether it ran or not, as SEQERR is STSKENA.SECLATE and only BLOCK.STSKACT clears STSKENA (216389H sheet 17 A42, A54; sheet 16 A33, A22 section 2; patent 4148098 col. 18, a timer to ensure timely sector task processing): KSEC BLOCKing at the end of cycle 506 is late, while Interim 62af764 cancelled the window when KSEC was switched to") {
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
  run(scheduler, seclateCycle - 1);
  controller.blockKSEC();
  CHECK((controller.kstat() & dataLate) == dataLate);
}

TEST_CASE("DiskController keeps DATALATE through the next sector pulse until CLRSTAT, as SEQERR's latch A45 section 2 has only CLRSTAT' at its S' and no sector mark input (216389H sheet 11, sheet 17): with a pack in DP0, KSTAT 27420B after the pulse at the end of cycle 19600, 27400B after CLRSTAT, diverging from ContrAlto 2's DATALATE cleared at each sector pulse") {
  const int            sector2Cycle    = 19600;
  const unsigned short sector2DataLate = 027420;
  const unsigned short sector2Clear    = 027400;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, sector2Cycle);
  CHECK(controller.kstat() == sector2DataLate);
  controller.clrstat();
  CHECK(controller.kstat() == sector2Clear);
}

TEST_CASE("DiskController does not wake KWD with WFFO 0 before a 1-bit comes, whatever BCLKSRC, as KWD wakes only at a carry of the bit counter A69 and A69 is loaded with 15 until a 1-bit reaches HIORDBIT (216389H sheet 12 A69, A67, A68; manual p.47 WFFO): KCOMM_ 0, the crystal clock (BCLKSRC 0) and WFFO 0, gives no wake up to the end of cycle 2000, before the header's sync word, while Interim 62af764 woke KWD at every word time with BCLKSRC 0") {
  const int            beforeHeaderSyncCycle = 2000;
  const unsigned short allClear              = 0;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.loadKCOMM(allClear);
  bool woken = false;
  for (int cycle = 1; cycle < beforeHeaderSyncCycle; cycle++) {
    scheduler.cycle();
    woken = woken || wakeups.hasWakeup(Task::KWD);
  }
  CHECK_FALSE(woken);
}

TEST_CASE("DiskController wakes KWD at each word time once KCOMM_ clears WDINHIB with WFFO set, the bit counter running from the first bit: with no pack, so no sector mark and no SECLATE, the first word time, counted from the fixed sector period, ends cycle 57, diverging from ContrAlto 2's cycle 58, and KWD wakes a cycle later, through A53 and A43, at the end of cycle 58 (216389H sheet 12; Interim 62af764 had KCOMM_ 0 wake KWD too, with BCLKSRC 0)") {
  const int            firstWordCycle = 58;
  const unsigned short transferNow    = 04000;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.reset();
  scheduler.cycle();
  controller.loadKCOMM(transferNow);
  run(scheduler, firstWordCycle - 2);
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
  scheduler.cycle();
  CHECK(wakeups.highestPriorityTask() == Task::KWD);
}

TEST_CASE("DiskController holds the bit counter cleared while SECLATE runs, as A69's CLR' is SECLATE, low for 86 us after each sector mark (216389H sheet 12 A69, sheet 16 A31 section 1): with a pack in DP0 and WDINHIB 0, KWD's first wake comes a word time after SECLATE ends, 95606 ns or 9.95 word times after the mark, ending in cycle 563, and A53 and A43 wake KWD at the end of cycle 564 (sheet 12), instead of Interim 62af764's first word time at the end of cycle 57") {
  const int            firstWordCycle = 564;
  const unsigned short transferNow    = 04000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, firstWordCycle - 2);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController wakes KSEC one cycle later for each cycle the system clock stops while the sector mark goes through A21 and A22 to STSKENA, as their SYSCLKB' comes from KSYSCLK, which the display board's sheet 14 ANDs with STOP' and STOPCLK', so a memory wait or an RDRAM or WRTRAM stop holds it (216389H sheet 16 A21, A22; sheet 17 SYSCLKA, SYSCLKB from KSYSCLK; 216339G sheet 14) (unpatched ContrAlto 2 and Interim c6241032 woke KSEC at the end of cycle 3 whatever the processor did)") {
  const int       wakeupCycle = 5;
  DiskPackFake    pack;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.blockKSEC();
  scheduler.cycle();
  controller.stopKSYSCLK();
  scheduler.cycle();
  controller.stopKSYSCLK();
  run(scheduler, wakeupCycle - 3);
  CHECK_FALSE(wakeups.hasWakeup(Task::KSEC));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KSEC));
}

TEST_CASE("DiskController wakes KWD 1 cycle after the cycle its word time ends in, as WDDONE' goes through A53 section 1 on SYSCLKB' and A43 section 1 on SYSCLKA' to WAKEKWDT', 1 to 2 cycles after the word (216389H sheet 12 A53, A43): with a pack in DP0 and WDINHIB 0, the first word time after SECLATE ends in cycle 563 and KWD wakes at the end of cycle 564, where ContrAlto 2 wakes it at the end of its word time") {
  const int            wakeupCycle = 564;
  const unsigned short transferNow = 04000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, wakeupCycle - KSEC_WAKEUP_CYCLE - 1);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController wakes KWD one cycle later for each cycle the system clock stops while WDDONE' goes through A53 section 1 and A43 section 1, as their SYSCLKB' and SYSCLKA' come from KSYSCLK, which the display board's sheet 14 ANDs with STOP' and STOPCLK' (216389H sheet 12 A53, A43; sheet 17 SYSCLKA, SYSCLKB from KSYSCLK; 216339G sheet 14): with a pack in DP0 and WDINHIB 0, the first word time after SECLATE ends in cycle 563, the clock stops in cycle 564 and KWD wakes at the end of cycle 565 (unpatched ContrAlto 2 and Interim c6241032 woke it at the end of cycle 564 whatever the processor did)") {
  const int            wordCycle   = 563;
  const int            wakeupCycle = 565;
  const unsigned short transferNow = 04000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, wordCycle - KSEC_WAKEUP_CYCLE);
  controller.stopKSYSCLK();
  scheduler.cycle();
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  run(scheduler, wakeupCycle - wordCycle - 2);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController keeps waking KWD after SEQERR, as DATALATE reaches neither the bit counter A69 nor the KWD wakeup chain A43, A53 and drops only the read and write gates through KFER (216389H sheets 12, 14 and 17): after a KSEC that has not BLOCKed by the end of SECLATE, KWD still wakes at the end of cycle 564, while Interim 62af764 stopped KWD for the rest of the sector") {
  const int            firstWordCycle = 564;
  const unsigned short transferNow    = 04000;
  const unsigned short dataLate       = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.loadKCOMM(transferNow);
  run(scheduler, firstWordCycle - 1);
  CHECK((controller.kstat() & dataLate) == dataLate);
  CHECK(wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController sets DATALATE when KWD has not BLOCKed by the last bit cell of the next word, as SEQERR's WDTSKENA.CARRY latches it (216389H sheet 17, A42; CARRY is the bit counter A69 at 15, sheet 12): woken at the first word time after SECLATE releases the counter (sheet 12 A69), it is late in the bit cell that starts 9006 ns into the next word, at the end of cycle 616 (Interim 62af764, with no SECLATE hold-off: 110), which ContrAlto 2 never tells") {
  const int            firstWordCycle = 564;
  const int            lateCycle      = 616;
  const unsigned short transferNow    = 04000;
  const unsigned short dataLate       = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, firstWordCycle - KSEC_WAKEUP_CYCLE);
  CHECK(wakeups.hasWakeup(Task::KWD));
  run(scheduler, lateCycle - firstWordCycle - 1);
  CHECK((controller.kstat() & dataLate) == 0);
  scheduler.cycle();
  CHECK((controller.kstat() & dataLate) == dataLate);
}

TEST_CASE("DiskController with a Diablo 44 pack in the selected drive times its words with the 5.517 MHz crystal the Alto I disk controller has for the Model 44 (AltoI_Schematics p.45, DISK CONTROLLER page 6), halved to bit cells of 362.5 ns: words of 16 bit cells, 5800 ns, the first ending a word time after SECLATE, 91800 ns after the mark, in cycle 540, KWD woken at the end of cycle 541, and late in the bit cell that starts 5438 ns into the next word, at the end of cycle 572, where a Diablo 31's come at 564 and 616") {
  const int            diablo44Cylinders = 406;
  const int            firstWordCycle    = 541;
  const int            lateCycle         = 572;
  const unsigned short transferNow       = 04000;
  const unsigned short dataLate          = 020;
  DiskPackFake         pack(diablo44Cylinders);
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, firstWordCycle - KSEC_WAKEUP_CYCLE - 1);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KWD));
  run(scheduler, lateCycle - firstWordCycle - 1);
  CHECK((controller.kstat() & dataLate) == 0);
  scheduler.cycle();
  CHECK((controller.kstat() & dataLate) == dataLate);
}

TEST_CASE("DiskController with a Diablo 44 pack in the selected drive gives each sector the 359 whole word times of 5800 ns that fit in its 25/12 ms, where a Diablo 31's sector has 347, and SECLATE holds the bit counter cleared for the first 86 us (216389H sheet 12 A69): KWD, BLOCKing at each, is woken at the 344 word times left after SECLATE, (2083333 - 86000) / 5800, from one sector pulse to the next") {
  const int            diablo44Cylinders = 406;
  const int            sector2Cycle      = 12250;
  const int            wordTimes         = 344;
  const unsigned short transferNow       = 04000;
  DiskPackFake         pack(diablo44Cylinders);
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  int                  wakes             = 0;
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  for (int cycle = 1; cycle < sector2Cycle; cycle++) {
    scheduler.cycle();
    if (wakeups.hasWakeup(Task::KWD)) {
      wakes++;
      controller.blockKWD();
    }
  }
  CHECK(wakes == wordTimes);
}

TEST_CASE("DiskController keeps DATALATE clear when KCOMM_ sets WDINHIB before KWD BLOCKs, as WDALLOW 0 clears WDTSKENA, A43 section 1, and with it SEQERR's WDTSKENA.CARRY (216389H sheets 12 and 17): KWD woken at the end of cycle 564, a word time after SECLATE, is not late at the end of cycle 616") {
  const int            firstWordCycle = 564;
  const int            lateCycle      = 616;
  const unsigned short transferNow    = 04000;
  const unsigned short wdinhib        = 024000;
  const unsigned short dataLate       = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, firstWordCycle - KSEC_WAKEUP_CYCLE);
  controller.loadKCOMM(wdinhib);
  run(scheduler, lateCycle - firstWordCycle);
  CHECK((controller.kstat() & dataLate) == 0);
}

TEST_CASE("DiskController KCOMM_ setting WDINHIB removes KWD's pending wakeup, as WDALLOW 0 clears A53 section 1 and A43 section 1, whose Qs make WAKEKWDT' (216389H sheet 12 A53, A43): KWD woken at the end of cycle 564, a word time after SECLATE, has no wakeup after KCOMM_ 24000B, where Interim 28da092c and ContrAlto 2 kept it until KWD's BLOCK") {
  const int            firstWordCycle = 564;
  const unsigned short transferNow    = 04000;
  const unsigned short wdinhib        = 024000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, firstWordCycle - KSEC_WAKEUP_CYCLE);
  REQUIRE(wakeups.hasWakeup(Task::KWD));
  controller.loadKCOMM(wdinhib);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController keeps a word time that ends while WDINHIB is 1 pending and wakes KWD when KCOMM_ clears WDINHIB, as WDDONE' sets A43 section 2, which WDALLOW does not clear, and WDALLOW then lets A53 section 1 on SYSCLKB' and A43 section 1 on SYSCLKA' carry it to WAKEKWDT' (216389H sheet 12 A43, A53): KCOMM_ 24000B in cycle 560, the word time ending in cycle 563, KCOMM_ 4000B in cycle 571 wakes KWD at the end of cycle 572, where Interim 28da092c and ContrAlto 2 waited for the next word time") {
  const int            inhibitCycle = 560;
  const int            allowCycle   = 571;
  const int            wakeupCycle  = 572;
  const unsigned short transferNow  = 04000;
  const unsigned short wdinhib      = 024000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, inhibitCycle - 1 - KSEC_WAKEUP_CYCLE);
  controller.loadKCOMM(wdinhib);
  run(scheduler, allowCycle - inhibitCycle);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  controller.loadKCOMM(transferNow);
  run(scheduler, wakeupCycle - allowCycle);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController keeps pending a word time whose wakeup KCOMM_ setting WDINHIB stops on its way through A53 section 1 and A43 section 1, as WDALLOW clears them but not A43 section 2, which caught WDDONE' (216389H sheet 12 A43, A53): the word time ending in cycle 563, KCOMM_ 24000B in cycle 564, KCOMM_ 4000B in cycle 571 wakes KWD at the end of cycle 572, where Interim 28da092c and ContrAlto 2 waited for the next word time") {
  const int            inhibitCycle = 564;
  const int            allowCycle   = 571;
  const int            wakeupCycle  = 572;
  const unsigned short transferNow  = 04000;
  const unsigned short wdinhib      = 024000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  run(scheduler, inhibitCycle - 1 - KSEC_WAKEUP_CYCLE);
  controller.loadKCOMM(wdinhib);
  run(scheduler, allowCycle - inhibitCycle);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  controller.loadKCOMM(transferNow);
  run(scheduler, wakeupCycle - allowCycle);
  CHECK_FALSE(wakeups.hasWakeup(Task::KWD));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController keeps DATALATE clear while KWD BLOCKs within each word") {
  const int            sectorCycles = 19600;
  const unsigned short transferNow  = 04000;
  const unsigned short dataLate     = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKCOMM(transferNow);
  for (int cycle = KSEC_WAKEUP_CYCLE; cycle < sectorCycles; cycle++) {
    scheduler.cycle();
    if (wakeups.hasWakeup(Task::KWD)) {
      controller.blockKWD();
    }
  }
  CHECK((controller.kstat() & dataLate) == 0);
}

TEST_CASE("DiskController does not wake KWD after reset: WDINHIB is set") {
  const int       firstWordCycle = 58;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  controller.reset();
  run(scheduler, firstWordCycle);
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
}

static unsigned short firstWordRead(Scheduler& scheduler, PriorityEncoder& wakeups, DiskController& controller) {
  const unsigned short readAfterSync = 0;
  const int            sectorCycles  = 19601;
  controller.blockKSEC();
  controller.loadKCOMM(readAfterSync);
  for (int cycle = 0; cycle < sectorCycles && controller.kdata() == 0; cycle++) {
    scheduler.cycle();
    if (wakeups.hasWakeup(Task::KWD)) {
      controller.blockKWD();
    }
  }
  return controller.kdata();
}

TEST_CASE("DiskController with WFFO 0 holds the bit counter until the sync word: the first word KDATA gets is the one after the header's sync word, its last word, of the sector under the heads") {
  const int          sector1  = 1;
  const int          lastWord = 1;
  DiskPackFake       pack;
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  DiskController     controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  CHECK(firstWordRead(scheduler, wakeups, controller) == DiskPackFake::word(0, 0, sector1, DiskRecord::HEADER, lastWord));
}

TEST_CASE("DiskController reads no word while a fatal error is latched, as RDGATE and WRTGATE need KFER' (216389H sheet 14): after a STROBE to cylinder 203 has latched SEEKFAIL, a read of the sector gets nothing, where ContrAlto 2 reads its header") {
  const unsigned short cylinder203 = 203 << 3;
  const unsigned short sendadr     = 02000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder203);
  controller.strobe();
  controller.loadKDATA(0);
  CHECK(firstWordRead(scheduler, wakeups, controller) == 0);
}

TEST_CASE("DiskController reads no word while KSEC's wakeup is pending, as RDGATE and WRTGATE need WAKEKST' (216389H sheet 14): with KSEC awake through a CLRSTAT that clears the DATALATE its lateness latched, the rest of the sector reads nothing, where ContrAlto 2 reads its header") {
  const int            seclateCycle = 507;
  const int            sector2Cycle = 19600;
  const unsigned short readAll      = 0;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(readAll);
  run(scheduler, seclateCycle);
  controller.clrstat();
  bool read = false;
  for (int cycle = seclateCycle; cycle < sector2Cycle - 1; cycle++) {
    scheduler.cycle();
    read = read || controller.kdata() != 0;
  }
  CHECK(wakeups.hasWakeup(Task::KSEC));
  CHECK_FALSE(read);
}

TEST_CASE("DiskController KADR_ selects the head that KDATA[13] holds, as the manual's KADR_ says") {
  const int            head1    = 1;
  const int            sector1  = 1;
  const int            lastWord = 1;
  const unsigned short a13      = 04;
  const unsigned short readAll  = 0;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.loadKDATA(a13);
  controller.loadKADR(readAll);
  CHECK(firstWordRead(scheduler, wakeups, controller) == DiskPackFake::word(0, head1, sector1, DiskRecord::HEADER, lastWord));
}

TEST_CASE("DiskController XFRDAT tells whether the command in KADR wants data transfer: C[14] 1 terminates after the seek (manual 6.0, 6.1)") {
  const unsigned short transfer   = 0;
  const unsigned short noTransfer = 02;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadKADR(transfer);
  CHECK(controller.xfrdat());
  controller.loadKADR(noTransfer);
  CHECK_FALSE(controller.xfrdat());
}

TEST_CASE("DiskController RWC tells the current record's action of KADR, C[8-9] for the header: 3 to write, 2 to check, 0 to read (manual 6.1)") {
  const unsigned short readHeader  = 0;
  const unsigned short checkHeader = 0100;
  const unsigned short writeHeader = 0200;
  const unsigned short writeToo    = 0300;
  const int            read        = 0;
  const int            check       = 2;
  const int            write       = 3;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadKADR(readHeader);
  CHECK(controller.rwc() == read);
  controller.loadKADR(checkHeader);
  CHECK(controller.rwc() == check);
  controller.loadKADR(writeHeader);
  CHECK(controller.rwc() == write);
  controller.loadKADR(writeToo);
  CHECK(controller.rwc() == write);
}

TEST_CASE("DiskController INCRECNO presents the next record: RECNO maps record numbers 0, 1, 2 to 0, 2, 3 and RWC tells the label's action, then the data's (manual 6.1)") {
  const unsigned short readHeaderCheckLabelWriteData = 0030;
  const int            header                        = 0;
  const int            label                         = 2;
  const int            data                          = 3;
  const int            read                          = 0;
  const int            check                         = 2;
  const int            write                         = 3;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadKADR(readHeaderCheckLabelWriteData);
  CHECK(controller.recno() == header);
  CHECK(controller.rwc()   == read);
  controller.increcno();
  CHECK(controller.recno() == label);
  CHECK(controller.rwc()   == check);
  controller.increcno();
  CHECK(controller.recno() == data);
  CHECK(controller.rwc()   == write);
}

TEST_CASE("DiskController XFRDAT keeps the C[14] that KADR_ loaded while INCRECNO shifts KADR") {
  const unsigned short noTransferWithDataBits = 0006;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadKADR(noTransferWithDataBits);
  controller.increcno();
  controller.increcno();
  CHECK_FALSE(controller.xfrdat());
}

TEST_CASE("DiskController INCRECNO keeps shifting the 74195s A36 and A37 past the data record, whose QAs, RECNO(1) and RECNO(0), take RECNO(0) and NOT RECNO(1) and whose QDs give the action, the GND KADR_ loaded into the A stages reaching them at the 3rd shift (216389H sheet 10 A36, A37, A56): with C[8-14] all ones, RECNO goes 0, 2, 3, 1, 0, 2, 3, 1 and RWC write, write, write, read, check, write, write, read, where Interim halted at the 4th INCRECNO, read C[14] into the action at the 3rd, and ContrAlto 2 throws") {
  const unsigned short writeAllNoTransfer = 0376;
  const int            read               = 0;
  const int            check              = 2;
  const int            write              = 3;
  const int            recnos[8]          = {0, 2, 3, 1, 0, 2, 3, 1};
  const int            actions[8]         = {write, write, write, read, check, write, write, read};
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadKADR(writeAllNoTransfer);
  for (int shifts = 0; shifts < 8; shifts++) {
    CHECK(controller.recno() == recnos[shifts]);
    CHECK(controller.rwc()   == actions[shifts]);
    controller.increcno();
  }
}

TEST_CASE("DiskController SWRNRDY tells the selected drive is not ready to accept a command: no pack in it; KADR_ selects the drive KDATA[14] holds") {
  const unsigned short a14 = 02;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  CHECK(controller.swrnrdy());
  controller.loadPack(DiskUnit::DP0, &pack);
  CHECK_FALSE(controller.swrnrdy());
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  CHECK(controller.swrnrdy());
}

TEST_CASE("DiskController STROBE without SENDADR seeks to cylinder 0, as SENDADR gates only CYL(0-8)' and RESTOR', which then all stay inactive, and not the STROBE' to the drive (216389H sheet 18 A40, sheet 13): from cylinder 4 with KDATA[4-12] 7, STROBON comes on and the arm arrives at cylinder 0 after the 32.2 ms of 4 tracks, at the end of cycle 189336, where Interim halted and ContrAlto 2 throws") {
  const unsigned short cylinder4    = 4 << 3;
  const unsigned short cylinder7    = 7 << 3;
  const unsigned short sendadr      = 02000;
  const unsigned short noSendadr    = 0;
  const int            arrivalCycle = 189336;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder4);
  controller.strobe();
  run(scheduler, arrivalCycle);
  controller.loadKCOMM(noSendadr);
  controller.loadKDATA(cylinder7);
  controller.strobe();
  CHECK(controller.strobon());
  run(scheduler, arrivalCycle - 1);
  CHECK(controller.swrnrdy());
  scheduler.cycle();
  CHECK_FALSE(controller.swrnrdy());
}

TEST_CASE("DiskController STROBE seeks to the cylinder in KDATA[4-12] in the Diablo 31's seek time, 15 + 8.6 * sqrt(dt) ms (Alto Hardware Manual Fig. 7): seek in progress (S[9]) and SWRNRDY for the 32.2 ms of 4 tracks, until the arm arrives at the end of cycle 189336") {
  const unsigned short cylinder4    = 4 << 3;
  const unsigned short sendadr      = 02000;
  const unsigned short seek         = 0100;
  const int            arrivalCycle = 189336;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKDATA(cylinder4);
  controller.loadKCOMM(sendadr);
  controller.strobe();
  CHECK((controller.kstat() & seek) == seek);
  CHECK(controller.swrnrdy());
  run(scheduler, arrivalCycle - 1);
  CHECK((controller.kstat() & seek) == seek);
  CHECK(controller.swrnrdy());
  scheduler.cycle();
  CHECK((controller.kstat() & seek) == 0);
  CHECK_FALSE(controller.swrnrdy());
}

TEST_CASE("DiskController restores in the time of a seek to cylinder 0, as no Alto document gives the restore a time of its own: 32.2 ms from cylinder 4 (Alto Hardware Manual Fig. 7)") {
  const unsigned short cylinder4    = 4 << 3;
  const unsigned short restore      = 1;
  const unsigned short sendadr      = 02000;
  const int            arrivalCycle = 189336;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder4);
  controller.strobe();
  run(scheduler, arrivalCycle);
  controller.loadKDATA(restore);
  controller.loadKADR(0);
  controller.strobe();
  run(scheduler, arrivalCycle - 1);
  CHECK(controller.swrnrdy());
  scheduler.cycle();
  CHECK_FALSE(controller.swrnrdy());
}

TEST_CASE("DiskController STROBON tells the seek strobe is still on (Alto Hardware Manual p.48), apart from the seek in progress (S[9], p.45): it ends when the drive gives ADDRACK, 22.5 to 47.5 us after STROBE at the start of the seek (Diablo Series 30 Maintenance 81503-03 p.3-1, p.3-2, Fig. 3-1), taken as 35 us, at the end of cycle 206, while S[9] and SWRNRDY last until the arm arrives") {
  const unsigned short cylinder2      = 2 << 3;
  const unsigned short sendadr        = 02000;
  const unsigned short seek           = 0100;
  const int            strobeEndCycle = 206;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKDATA(cylinder2);
  controller.loadKCOMM(sendadr);
  controller.strobe();
  run(scheduler, strobeEndCycle - 1);
  CHECK(controller.strobon());
  scheduler.cycle();
  CHECK_FALSE(controller.strobon());
  CHECK((controller.kstat() & seek) == seek);
  CHECK(controller.swrnrdy());
}

TEST_CASE("DiskController STROBE to the cylinder the arm is on still turns STROBON on until ADDRACK, as the drive acknowledges the address even if there is no change from the previous address (Diablo Series 30 Maintenance 81503-03 p.3-2), with no seek in progress (S[9]) and SWRNRDY off, as Ready to S/R/W stays true for the present address (p.3-2)") {
  const unsigned short cylinder0      = 0;
  const unsigned short sendadr        = 02000;
  const unsigned short seek           = 0100;
  const int            strobeEndCycle = 206;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKDATA(cylinder0);
  controller.loadKCOMM(sendadr);
  controller.strobe();
  CHECK((controller.kstat() & seek) == 0);
  CHECK_FALSE(controller.swrnrdy());
  run(scheduler, strobeEndCycle - 1);
  CHECK(controller.strobon());
  scheduler.cycle();
  CHECK_FALSE(controller.strobon());
}

TEST_CASE("DiskController STROBE to a cylinder the pack does not have fails the seek: KSTAT's SEEKFAIL (S[8]), no seek in progress (S[9]), and STROBON until the drive gives Logical Address Interlock instead of ADDRACK, with ADDRACK's timing (Diablo Series 30 Maintenance 81503-03 p.3-1, p.3-2, Fig. 3-1)") {
  const unsigned short cylinder203    = 203 << 3;
  const unsigned short sendadr        = 02000;
  const unsigned short seekFail       = 0200;
  const unsigned short seek           = 0100;
  const int            strobeEndCycle = 206;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder203);
  controller.strobe();
  CHECK((controller.kstat() & seekFail) == seekFail);
  CHECK((controller.kstat() & seek) == 0);
  run(scheduler, strobeEndCycle - 1);
  CHECK(controller.strobon());
  scheduler.cycle();
  CHECK_FALSE(controller.strobon());
}

TEST_CASE("DiskController keeps SEEKFAIL through a later STROBE to a cylinder the pack has, until CLRSTAT, as A44 latches the drive's Logical Address Interlock and only CLRSTAT' clears it (216389H sheet 13 A44, SEEKFAIL the NAND of A44-7, LAI' and SKINC'), where ContrAlto 2 clears it at that STROBE") {
  const unsigned short cylinder203 = 203 << 3;
  const unsigned short cylinder0   = 0;
  const unsigned short sendadr     = 02000;
  const unsigned short seekFail    = 0200;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder203);
  controller.strobe();
  controller.loadKDATA(cylinder0);
  controller.strobe();
  CHECK((controller.kstat() & seekFail) == seekFail);
  controller.clrstat();
  CHECK((controller.kstat() & seekFail) == 0);
}

TEST_CASE("DiskController fails a seek at the cylinders of the drive, not of the pack image: a Diablo 31 seeks up to cylinder 202 and fails 203 whatever the image holds, and a Model 44 seeks up to 405 and fails 406, as the drive gives Logical Address Interlock for an address past its own cylinders (216389H sheet 13 A44; Alto OS Manual Table 2.2), where ContrAlto 2 compares with the image's cylinders") {
  const int            shortImageCylinders = 100;
  const int            diablo44Cylinders   = 406;
  const unsigned short sendadr             = 02000;
  const unsigned short seekFail            = 0200;
  const unsigned short seek                = 0100;
  SUBCASE("a Diablo 31 with an image of 100 cylinders") {
    DiskPackFake    pack(shortImageCylinders);
    Scheduler       scheduler;
    PriorityEncoder wakeups;
    DiskController  controller(&scheduler, &wakeups);
    controller.loadPack(DiskUnit::DP0, &pack);
    controller.reset();
    controller.loadKCOMM(sendadr);
    controller.loadKDATA(202 << 3);
    controller.strobe();
    CHECK((controller.kstat() & seekFail) == 0);
    CHECK((controller.kstat() & seek) == seek);
    controller.loadKDATA(203 << 3);
    controller.strobe();
    CHECK((controller.kstat() & seekFail) == seekFail);
  }
  SUBCASE("a Model 44") {
    DiskPackFake    pack(diablo44Cylinders);
    Scheduler       scheduler;
    PriorityEncoder wakeups;
    DiskController  controller(&scheduler, &wakeups);
    controller.loadPack(DiskUnit::DP0, &pack);
    controller.reset();
    controller.loadKCOMM(sendadr);
    controller.loadKDATA(405 << 3);
    controller.strobe();
    CHECK((controller.kstat() & seekFail) == 0);
    controller.loadKDATA(406 << 3);
    controller.strobe();
    CHECK((controller.kstat() & seekFail) == seekFail);
  }
}

TEST_CASE("DiskController STROBE fails the seek when the selected drive has no pack and keeps STROBON on until A52 section 2 times out, R8 24 kOhm and C2 0.01 uF, about 69 us, at the end of cycle 406, as no drive gives ADDRACK or Logical Address Interlock to end it sooner (216389H sheet 13 A52, A63; material list item 38), where ContrAlto 2 turns no STROBON on") {
  const unsigned short sendadr        = 02000;
  const unsigned short seekFail       = 0200;
  const int            strobeEndCycle = 406;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.strobe();
  CHECK((controller.kstat() & seekFail) == seekFail);
  run(scheduler, strobeEndCycle - 1);
  CHECK(controller.strobon());
  scheduler.cycle();
  CHECK_FALSE(controller.strobon());
}

TEST_CASE("DiskController KADR_ with KDATA[15] asks for a restore: STROBE then seeks cylinder 0 whatever KDATA[4-12] holds, so with the arm at cylinder 0 nothing moves") {
  const unsigned short cylinder5Restore = (5 << 3) | 1;
  const unsigned short sendadr          = 02000;
  const unsigned short seek             = 0100;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKDATA(cylinder5Restore);
  controller.loadKADR(0);
  controller.loadKCOMM(sendadr);
  controller.strobe();
  CHECK((controller.kstat() & seek) == 0);
  CHECK_FALSE(controller.swrnrdy());
}

TEST_CASE("DiskController takes the restore from the address of each command, as SENDADR transmits KDATA[4-12] and KDATA[15] with every STROBE (Alto Hardware Manual p.47): after a restore with the arm at cylinder 0, the next KADR_ without KDATA[15] seeks its own cylinder") {
  const unsigned short restore   = 1;
  const unsigned short cylinder5 = 5 << 3;
  const unsigned short sendadr   = 02000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(restore);
  controller.loadKADR(0);
  controller.strobe();
  controller.loadKDATA(cylinder5);
  controller.loadKADR(0);
  controller.strobe();
  CHECK(controller.strobon());
}

TEST_CASE("DiskController forgets the restore once a seek arrives") {
  const unsigned short cylinder2       = 2 << 3;
  const unsigned short restore         = 1;
  const unsigned short cylinder5       = 5 << 3;
  const unsigned short sendadr         = 02000;
  const int            twoTracksCycles = 159778;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder2);
  controller.strobe();
  run(scheduler, twoTracksCycles);
  controller.loadKDATA(restore);
  controller.loadKADR(0);
  controller.strobe();
  run(scheduler, twoTracksCycles);
  CHECK_FALSE(controller.strobon());
  controller.loadKDATA(cylinder5);
  controller.strobe();
  CHECK(controller.strobon());
}

TEST_CASE("DiskController wakes KSEC at the sector pulse that comes while the arm moves, as the sector task is awakened by every sector signal from the disk (Alto Hardware Manual p.46) and its COMM goes to IDLE1 on STROBON (AltoIICode3.mu)") {
  const unsigned short cylinder200 = 200 << 3;
  const unsigned short sendadr     = 022000;
  const int            strobeCycle = 19000;
  const int            sector2     = 19602;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, strobeCycle);
  wakeups.removeWakeup(Task::KSEC);
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder200);
  controller.strobe();
  run(scheduler, sector2 - strobeCycle);
  CHECK(sectorOf(controller) == 2);
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
}

TEST_CASE("DiskController KCOMM_ with SENDADR while KDATA[14] is set leaves the seek in progress, as KCOM_ only loads XFEROFF, WDINHIB, BCLKSRC, WFFO and SENDADR (Alto Hardware Manual p.47), instead of ContrAlto 2's drive made ready again") {
  const unsigned short cylinder2 = 2 << 3;
  const unsigned short a14       = 02;
  const unsigned short sendadr   = 022000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder2);
  controller.strobe();
  CHECK(controller.swrnrdy());
  controller.loadKDATA(a14);
  controller.loadKCOMM(sendadr);
  CHECK(controller.swrnrdy());
  CHECK(controller.strobon());
}

TEST_CASE("DiskController sets WDINIT when KCOMM_ sets WDINHIB and holds it set while WDINHIB is 1, as WDALLOW is the S' of WDINIT's flip-flop A53 section 2: KWD's BLOCK resets it only once KCOMM_ has cleared WDINHIB, and removes KWD's wakeup either way (216389H sheet 12 A53 section 2), where Interim 28da092c and ContrAlto 2 reset it at a BLOCK while WDINHIB was 1") {
  const unsigned short wdinhib = 020000;
  const unsigned short wdallow = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  CHECK_FALSE(controller.wdinit());
  controller.loadKCOMM(wdinhib);
  CHECK(controller.wdinit());
  wakeups.assertWakeup(Task::KWD);
  controller.blockKWD();
  CHECK(controller.wdinit());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  controller.loadKCOMM(wdallow);
  CHECK(controller.wdinit());
  wakeups.assertWakeup(Task::KWD);
  controller.blockKWD();
  CHECK_FALSE(controller.wdinit());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("DiskController KSEC's BLOCK removes KSEC's wakeup with a pack in the selected drive, as no ERRWAKE then holds A21 section 1 set (216389H sheet 16)") {
  DiskPackFake    pack;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("DiskController CLRSTAT resets the error latches: SEEKFAIL, NOTRDY, DATALATE and CHSM (S[13]); the sector number and S[4-7] stay: KSTAT 17660B after a STROBE to DP1 with no pack, 17400B after KADR_ selects DP0 with its pack again and CLRSTAT, as KSEC's COMM3 does KADR_ before STROB's CLRSTAT (AltoIICode3.mu)") {
  const int            seclateCycle = 507;
  const unsigned short a14          = 02;
  const unsigned short sendadr      = 022000;
  const unsigned short sector1Error = 017660;
  const unsigned short sector1Clear = 017400;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, seclateCycle);
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  controller.strobe();
  CHECK(controller.kstat() == sector1Error);
  controller.loadKDATA(0);
  controller.loadKADR(0);
  controller.clrstat();
  CHECK(controller.kstat() == sector1Clear);
}

TEST_CASE("DiskController KSTAT_ loads KSTAT[12-15] from BUS[12-15], but ORs BUS[13] into KSTAT[13] inverted, as ContrAlto 2 reads the schematics (the manual says ORed, not inverted)") {
  const unsigned short allOnes     = 017;
  const unsigned short allZeros    = 0;
  const unsigned short lowBits     = 017;
  const unsigned short idleError   = 013;
  const unsigned short chsm        = 04;
  const unsigned short chsmAndRest = 017;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadKSTAT(allOnes);
  CHECK((controller.kstat() & lowBits) == idleError);
  controller.loadKSTAT(allZeros);
  CHECK((controller.kstat() & lowBits) == chsm);
  controller.loadKSTAT(allOnes);
  CHECK((controller.kstat() & lowBits) == chsmAndRest);
}

TEST_CASE("DiskController NFER tells there is no fatal error in the latches: none of SEEKFAIL, NOTRDY, DATALATE, and a pack in the selected drive (ContrAlto 2)") {
  const int            seclateCycle = 507;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  CHECK_FALSE(controller.nfer());
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  CHECK(controller.nfer());
  run(scheduler, seclateCycle);
  CHECK_FALSE(controller.nfer());
  controller.clrstat();
  CHECK(controller.nfer());
}

TEST_CASE("DiskController NFER does not take a seek in progress for a fatal error: the drive is not ready to accept a command (SWRNRDY) but no latch holds an error, as the hardware's KFER is RDYLAT, SEQERR or not SEEKOK (MAME a2disk.cpp) and the microcode's WHYNRDY waits for the next sector on NFER (AltoIICode3.mu; Alto Hardware Manual p.48 NFER: fatal error in latches)") {
  const unsigned short cylinder2 = 2 << 3;
  const unsigned short sendadr   = 02000;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(cylinder2);
  controller.strobe();
  CHECK(controller.swrnrdy());
  CHECK(controller.nfer());
}

static void nextWordTime(Scheduler& scheduler, PriorityEncoder& wakeups, DiskController& controller) {
  while (wakeups.highestPriorityTask() != Task::KWD) {
    scheduler.cycle();
  }
  controller.blockKWD();
}

TEST_CASE("DiskController writing a record with WFFO set starts when KDATA_ gives the sync word 1: the record's words follow its sync word time, written from KDATA_ each word time, and reach the pack with the next sector (ContrAlto 2)") {
  const int            sector1      = 1;
  const unsigned short writeHeader  = 0200;
  const unsigned short transferNow  = 04000;
  const unsigned short syncWord     = 1;
  const unsigned short lastWord     = 0123456;
  const unsigned short firstWord    = 0154321;
  const int            sectorCycles = 19601;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKADR(writeHeader);
  controller.loadKDATA(syncWord);
  controller.loadKCOMM(transferNow);
  nextWordTime(scheduler, wakeups, controller);
  controller.loadKDATA(lastWord);
  nextWordTime(scheduler, wakeups, controller);
  controller.loadKDATA(firstWord);
  nextWordTime(scheduler, wakeups, controller);
  CHECK(pack.read(0, 0, sector1, DiskRecord::HEADER, 1) == DiskPackFake::word(0, 0, sector1, DiskRecord::HEADER, 1));
  run(scheduler, sectorCycles);
  CHECK(pack.read(0, 0, sector1, DiskRecord::HEADER, 1) == lastWord);
  CHECK(pack.read(0, 0, sector1, DiskRecord::HEADER, 0) == firstWord);
}

TEST_CASE("DiskController leaves the word clock running when KDATA_ gives the sync word while writing, as nothing but SECLATE and WFFO touches the bit counter A69 (216389H sheet 12): a header written from the first word time after SECLATE, its sync word going out in word time 9, is followed in the same sector by the header the pack held at word time 44, which a read then finds, while Interim 62af764 jumped the word clock to word time 44, ContrAlto 2's write cheat, and read the label instead") {
  const int            sector1     = 1;
  const unsigned short writeHeader = 0200;
  const unsigned short readAll     = 0;
  const unsigned short transferNow = 04000;
  const unsigned short syncWord    = 1;
  const unsigned short lastWord    = 0123456;
  const unsigned short firstWord   = 0154321;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKADR(writeHeader);
  controller.loadKDATA(syncWord);
  controller.loadKCOMM(transferNow);
  nextWordTime(scheduler, wakeups, controller);
  controller.loadKDATA(lastWord);
  nextWordTime(scheduler, wakeups, controller);
  controller.loadKDATA(firstWord);
  nextWordTime(scheduler, wakeups, controller);
  controller.loadKADR(readAll);
  controller.loadKCOMM(readAll);
  while (controller.kdata() == firstWord) {
    scheduler.cycle();
  }
  CHECK(controller.kdata() == DiskPackFake::word(0, 0, sector1, DiskRecord::HEADER, 1));
}

TEST_CASE("DiskController _KDATA gives back, while writing, the word KDATA_ loaded at the word time after it (ContrAlto 2)") {
  const unsigned short writeHeader = 0200;
  const unsigned short transferNow = 04000;
  const unsigned short word        = 0123456;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKADR(writeHeader);
  controller.loadKCOMM(transferNow);
  controller.loadKDATA(word);
  CHECK(controller.kdata() == 0);
  nextWordTime(scheduler, wakeups, controller);
  CHECK(controller.kdata() == word);
}

TEST_CASE("DiskController _KDATA keeps the word its input register holds through the next sector pulse, as the 8T10 latches A14 to A17 have CLR' tied off and load only at word boundaries (216389H sheet 9), where ContrAlto 2 clears it at each sector pulse") {
  const int            sector2Cycle = 19600;
  const unsigned short writeHeader  = 0200;
  const unsigned short transferNow  = 04000;
  const unsigned short word         = 0123456;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKADR(writeHeader);
  controller.loadKCOMM(transferNow);
  controller.loadKDATA(word);
  run(scheduler, sector2Cycle - KSEC_WAKEUP_CYCLE - 1);
  REQUIRE(controller.kdata() == word);
  scheduler.cycle();
  CHECK(controller.kdata() == word);
}

TEST_CASE("DiskController's sector pulse shows whether the drive KADR_ selected is ready: DP1 with no pack is not ready while DP0 has one (ContrAlto 2's NOTREADY of the selected drive)") {
  const unsigned short a14      = 02;
  const unsigned short notReady = 040;
  const int            sector2  = 19602;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  CHECK((controller.kstat() & notReady) == 0);
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  run(scheduler, sector2 - 1);
  CHECK((controller.kstat() & notReady) == notReady);
}

TEST_CASE("DiskController reads the pack in DP1 once KADR_ selects it with KDATA[14]") {
  const unsigned short a14          = 02;
  const int            sector2      = 2;
  const int            sector2Cycle = 19602;
  const int            lastWord     = 1;
  const unsigned short dp1Word      = 0123456;
  DiskPackFake         pack0;
  DiskPackFake         pack1;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  pack1.write(0, 0, sector2, DiskRecord::HEADER, lastWord, dp1Word);
  controller.loadPack(DiskUnit::DP0, &pack0);
  controller.loadPack(DiskUnit::DP1, &pack1);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  run(scheduler, sector2Cycle - KSEC_WAKEUP_CYCLE);
  CHECK(firstWordRead(scheduler, wakeups, controller) == dp1Word);
}

TEST_CASE("DiskController moves only the arm of the selected drive: after DP1 seeks cylinder 2, DP0's arm is still at cylinder 0") {
  const unsigned short dp1Cylinder2    = (2 << 3) | 02;
  const unsigned short dp0Cylinder0    = 0;
  const unsigned short sendadr         = 02000;
  const unsigned short seek            = 0100;
  const int            twoTracksCycles = 159778;
  DiskPackFake         pack0;
  DiskPackFake         pack1;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack0);
  controller.loadPack(DiskUnit::DP1, &pack1);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(dp1Cylinder2);
  controller.loadKADR(0);
  controller.strobe();
  CHECK(controller.strobon());
  run(scheduler, twoTracksCycles);
  CHECK_FALSE(controller.strobon());
  controller.loadKDATA(dp0Cylinder0);
  controller.loadKADR(0);
  controller.strobe();
  CHECK((controller.kstat() & seek) == 0);
  CHECK_FALSE(controller.swrnrdy());
}

TEST_CASE("DiskController lets each drive seek on its own after its STROBE, as each Diablo moves its arm by itself once it has the address (Alto Hardware Manual p.47 SENDADR; S[9] is the selected drive's seek in progress, p.45): KADR_ selecting DP1 while DP0 seeks shows DP1 ready and leaves its arm alone, and DP0's arm still arrives where its STROBE sent it") {
  const unsigned short dp0Cylinder2    = 2 << 3;
  const unsigned short dp1Cylinder0    = 02;
  const unsigned short sendadr         = 02000;
  const unsigned short seek            = 0100;
  const int            twoTracksCycles = 159778;
  DiskPackFake         pack0;
  DiskPackFake         pack1;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack0);
  controller.loadPack(DiskUnit::DP1, &pack1);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(dp0Cylinder2);
  controller.loadKADR(0);
  controller.strobe();
  controller.loadKDATA(dp1Cylinder0);
  controller.loadKADR(0);
  CHECK_FALSE(controller.swrnrdy());
  CHECK((controller.kstat() & seek) == 0);
  run(scheduler, twoTracksCycles);
  controller.strobe();
  CHECK((controller.kstat() & seek) == 0);
  CHECK_FALSE(controller.swrnrdy());
  controller.loadKDATA(dp0Cylinder2);
  controller.loadKADR(0);
  controller.strobe();
  CHECK((controller.kstat() & seek) == 0);
  CHECK_FALSE(controller.swrnrdy());
}

TEST_CASE("DiskController lets both drives seek at once: a STROBE to DP1 while DP0 seeks starts DP1's seek, and each arm arrives in its own seek time (Alto Hardware Manual Fig. 7)") {
  const unsigned short dp0Cylinder4     = 4 << 3;
  const unsigned short dp1Cylinder2     = (2 << 3) | 02;
  const unsigned short sendadr          = 02000;
  const int            twoTracksCycles  = 159778;
  const int            fourTracksCycles = 189336;
  DiskPackFake         pack0;
  DiskPackFake         pack1;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack0);
  controller.loadPack(DiskUnit::DP1, &pack1);
  controller.reset();
  controller.loadKCOMM(sendadr);
  controller.loadKDATA(dp0Cylinder4);
  controller.loadKADR(0);
  controller.strobe();
  controller.loadKDATA(dp1Cylinder2);
  controller.loadKADR(0);
  controller.strobe();
  run(scheduler, twoTracksCycles);
  CHECK_FALSE(controller.swrnrdy());
  controller.loadKDATA(dp0Cylinder4);
  controller.loadKADR(0);
  CHECK(controller.swrnrdy());
  run(scheduler, fourTracksCycles - twoTracksCycles);
  CHECK_FALSE(controller.swrnrdy());
}

TEST_CASE("DiskController KADR_ hands the head in KDATA[13] to the drive it selects with KDATA[14], as the manual's KADR_ loads both at once (ContrAlto 2 gives it to the drive selected before; the disk microcode cannot tell, since it always seeks after changing drives)") {
  const unsigned short a13a14       = 06;
  const int            head1        = 1;
  const int            sector2      = 2;
  const int            sector2Cycle = 19602;
  const int            lastWord     = 1;
  const unsigned short dp1Head1Word = 0123456;
  DiskPackFake         pack0;
  DiskPackFake         pack1;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  pack1.write(0, head1, sector2, DiskRecord::HEADER, lastWord, dp1Head1Word);
  controller.loadPack(DiskUnit::DP0, &pack0);
  controller.loadPack(DiskUnit::DP1, &pack1);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKDATA(a13a14);
  controller.loadKADR(0);
  run(scheduler, sector2Cycle - KSEC_WAKEUP_CYCLE);
  CHECK(firstWordRead(scheduler, wakeups, controller) == dp1Head1Word);
}

TEST_CASE("DiskController latches NOTRDY (S[10]) within one cycle of KADR_ selecting a drive that is not ready and holds it through the sector pulses until CLRSTAT, as A45 section 1 samples READY' at every SYSCLKA' and only CLRSTAT' clears it (216389H sheet 11): KSTAT 17440B right after KADR_ selects DP1 with no pack, 27460B after the pulse at the end of cycle 19600 with DP0 selected again, DATALATE too since ERRWAKE keeps STSKENA set when SECLATE ends (sheets 16 and 17; Interim 62af764: 27440B), 27400B after CLRSTAT, diverging from ContrAlto 2's NOTRDY recomputed at each pulse, 17400B and 27400B") {
  const unsigned short a14             = 02;
  const int            sector2Cycle    = 19600;
  const unsigned short sector1NotReady = 017440;
  const unsigned short sector2NotReady = 027460;
  const unsigned short sector2Clear    = 027400;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  CHECK(controller.kstat() == sector1NotReady);
  controller.loadKDATA(0);
  controller.loadKADR(0);
  run(scheduler, sector2Cycle - 1);
  CHECK(controller.kstat() == sector2NotReady);
  controller.clrstat();
  CHECK(controller.kstat() == sector2Clear);
}

TEST_CASE("DiskController CLRSTAT leaves NOTRDY set while the selected drive is not ready, as A45 section 1 sets again at the next SYSCLKA' from READY' (216389H sheet 11): KSTAT 17440B after CLRSTAT with no pack, diverging from ContrAlto 2's 17400B until the next pulse") {
  const unsigned short sector1NotReady = 017440;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.reset();
  scheduler.cycle();
  controller.clrstat();
  CHECK(controller.kstat() == sector1NotReady);
}

TEST_CASE("DiskController ERRWAKE wakes KSEC as soon as NOTRDY latches while the ready one-shot is idle, as ERRWAKE' from NOTRDY's latch and A31 section 2's Q' sets A21 section 1, the sector wakeup chain, without a sector mark (216389H sheets 11 and 16): KSEC wakes right after KADR_ selects DP1 with no pack, not at the next pulse as in ContrAlto 2") {
  const unsigned short a14 = 02;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
}

TEST_CASE("DiskController ERRWAKE wakes KSEC again when it BLOCKs while NOTRDY stays latched and no CLRSTAT started the ready one-shot, as ERRWAKE' holds A21 section 1 set (216389H sheet 16)") {
  const unsigned short a14 = 02;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  controller.blockKSEC();
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
}

TEST_CASE("DiskController ERRWAKE wakes KSEC 2.07 ms after a CLRSTAT while the selected drive is not ready, as CLRSTAT' triggers the ready one-shot A31 section 2, R9 15 kOhm and C3 0.47 uF, and ERRWAKE' waits for its end (216389H sheet 16; patent col. 18, simulated sector marks): not before the end of cycle 12172 after CLRSTAT, which ContrAlto 2 never does") {
  const unsigned short a14               = 02;
  const int            readyOneShotCycle = 12172;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  controller.clrstat();
  controller.blockKSEC();
  run(scheduler, readyOneShotCycle - 1);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  scheduler.cycle();
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
}

TEST_CASE("DiskController CLRSTAT with the selected drive ready starts no ERRWAKE, as READY' holds the ready one-shot A31 section 2 cleared and NOTRDY's latch stays clear (216389H sheets 11 and 16): KSEC sleeps until the next sector pulse") {
  const int       sector2Cycle = 19600;
  DiskPackFake    pack;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  run(scheduler, KSEC_WAKEUP_CYCLE);
  controller.blockKSEC();
  controller.clrstat();
  controller.blockKSEC();
  run(scheduler, sector2Cycle - KSEC_WAKEUP_CYCLE - 1);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("DiskController gives no sector mark while the selected drive has no pack, as SECT(4) is a bus line only the selected drive drives and R20 holds it high otherwise (216389H sheet 16 R20, sheet 18 A58; AltoIIMaintSchem p.243): with DP1 selected, the pulse at the end of cycle 19600 neither wakes KSEC nor starts SECLATE, while ContrAlto 2's one sector clock wakes KSEC and sets DATALATE 86 us later") {
  const unsigned short a14          = 02;
  const int            clrstatCycle = 19000;
  const int            sector2Cycle = 19600;
  const int            seclateCycle = 20114;
  const unsigned short dataLate     = 020;
  DiskPackFake         pack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.loadKDATA(a14);
  controller.loadKADR(0);
  run(scheduler, clrstatCycle - 1);
  controller.clrstat();
  controller.blockKSEC();
  run(scheduler, sector2Cycle - clrstatCycle);
  CHECK(sectorOf(controller) == 2);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  run(scheduler, seclateCycle - sector2Cycle);
  CHECK((controller.kstat() & dataLate) == 0);
}

TEST_CASE("DiskController passes a pack change in the selected drive through not ready, as the drive drops READY' while its pack is out and A45 section 1 latches it within one cycle, and ERRWAKE wakes KSEC (216389H sheets 11 and 16): KSTAT 17440B and KSEC awake right after DP0's pack is changed, 17400B after CLRSTAT, instead of ContrAlto 2's instant change, 17400B and KSEC asleep") {
  const unsigned short sector1NotReady = 017440;
  const unsigned short sector1Clear    = 017400;
  DiskPackFake         pack;
  DiskPackFake         otherPack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.clrstat();
  controller.blockKSEC();
  controller.loadPack(DiskUnit::DP0, &otherPack);
  CHECK(controller.kstat() == sector1NotReady);
  CHECK(wakeups.highestPriorityTask() == Task::KSEC);
  controller.clrstat();
  CHECK(controller.kstat() == sector1Clear);
}

TEST_CASE("DiskController leaves NOTRDY clear and KSEC asleep when the pack of the drive KADR_ did not select changes, as only the selected drive drives READY' (216389H sheet 11)") {
  const unsigned short sector1Clear = 017400;
  DiskPackFake         pack0;
  DiskPackFake         pack1;
  DiskPackFake         otherPack;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  DiskController       controller(&scheduler, &wakeups);
  controller.loadPack(DiskUnit::DP0, &pack0);
  controller.loadPack(DiskUnit::DP1, &pack1);
  controller.reset();
  scheduler.cycle();
  controller.blockKSEC();
  controller.clrstat();
  controller.blockKSEC();
  controller.loadPack(DiskUnit::DP1, &otherPack);
  CHECK(controller.kstat() == sector1Clear);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

class DiskRig {
public:
  DiskPackFake    pack0;
  DiskPackFake    pack1;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  DiskController  controller;
  ScheduledEvents events;

  DiskRig() :
  pack0(),
  pack1(),
  scheduler(),
  wakeups(),
  controller(&scheduler, &wakeups),
  events()
  {
    controller.loadPack(DiskUnit::DP0, &pack0);
    controller.loadPack(DiskUnit::DP1, &pack1);
    controller.reset();
    controller.addEventsTo(&events);
  }

  void saveTo(SnapshotWriter* writer) const {
    scheduler.saveTo(writer, &events);
    wakeups.saveTo(writer);
    controller.saveTo(writer);
  }

  void restoreFrom(SnapshotReader* reader) {
    scheduler.restoreFrom(reader, &events);
    wakeups.restoreFrom(reader);
    controller.restoreFrom(reader);
  }
};

TEST_CASE("DiskController restored from a snapshot with its Scheduler and wakeups runs on as the one saved: both drives seeking, KSTAT, KADR, KDATA, the sector, its word time and the disk events waiting") {
  const unsigned short dp0Cylinder4     = 4 << 3;
  const unsigned short dp1Cylinder2     = (2 << 3) | 02;
  const unsigned short sendadr          = 02000;
  const int            savedCycles      = 30000;
  const int            step             = 1000;
  const int            fourTracksCycles = 189336;
  DiskRig              saved;
  DiskRig              restored;
  saved.controller.loadKCOMM(sendadr);
  saved.controller.loadKDATA(dp0Cylinder4);
  saved.controller.loadKADR(0);
  saved.controller.strobe();
  saved.controller.loadKDATA(dp1Cylinder2);
  saved.controller.loadKADR(0);
  saved.controller.strobe();
  run(saved.scheduler, savedCycles);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved.controller, restored.controller));
  for (int cycles = 0; cycles < fourTracksCycles; cycles += step) {
    run(saved.scheduler, step);
    run(restored.scheduler, step);
    REQUIRE(restored.controller.kstat() == saved.controller.kstat());
    REQUIRE(restored.controller.kdata() == saved.controller.kdata());
    REQUIRE(restored.controller.swrnrdy() == saved.controller.swrnrdy());
    REQUIRE(restored.wakeups.hasWakeup(Task::KSEC) == saved.wakeups.hasWakeup(Task::KSEC));
  }
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DiskController restored from a snapshot taken between a word time and its carry sets DATALATE at the carry, as the one saved, when KWD has not BLOCKed: the carry waiting (216389H sheet 17), KWD woken at the end of cycle 564, a word time after SECLATE (sheet 12 A69), late at the end of cycle 616") {
  const int            firstWordCycle = 564;
  const int            savedCycles    = firstWordCycle;
  const int            lateCycle      = 616;
  const unsigned short transferNow    = 04000;
  const unsigned short dataLate       = 020;
  DiskRig              saved;
  DiskRig              restored;
  run(saved.scheduler, KSEC_WAKEUP_CYCLE);
  saved.controller.blockKSEC();
  saved.controller.loadKCOMM(transferNow);
  run(saved.scheduler, savedCycles - KSEC_WAKEUP_CYCLE);
  REQUIRE(saved.wakeups.hasWakeup(Task::KWD));
  SnapshotCopy::copy(saved, &restored);
  run(restored.scheduler, lateCycle - savedCycles - 1);
  CHECK((restored.controller.kstat() & dataLate) == 0);
  restored.scheduler.cycle();
  CHECK((restored.controller.kstat() & dataLate) == dataLate);
}

TEST_CASE("DiskController restored from a snapshot taken between a sector mark and STSKENA wakes KSEC when the one saved does, at the end of cycle 3, as the mark still goes through A21 and A22 (216389H sheet 16)") {
  DiskRig saved;
  DiskRig restored;
  saved.controller.blockKSEC();
  saved.scheduler.cycle();
  REQUIRE_FALSE(saved.wakeups.hasWakeup(Task::KSEC));
  SnapshotCopy::copy(saved, &restored);
  restored.scheduler.cycle();
  CHECK_FALSE(restored.wakeups.hasWakeup(Task::KSEC));
  restored.scheduler.cycle();
  CHECK(restored.wakeups.hasWakeup(Task::KSEC));
}

TEST_CASE("DiskController restored from a snapshot taken between a word time and WAKEKWDT' wakes KWD when the one saved does, at the end of cycle 564, as the word still goes through A53 and A43 (216389H sheet 12)") {
  const int            wordTimeCycle = 563;
  const unsigned short transferNow   = 04000;
  DiskRig              saved;
  DiskRig              restored;
  run(saved.scheduler, KSEC_WAKEUP_CYCLE);
  saved.controller.blockKSEC();
  saved.controller.loadKCOMM(transferNow);
  run(saved.scheduler, wordTimeCycle - KSEC_WAKEUP_CYCLE);
  REQUIRE_FALSE(saved.wakeups.hasWakeup(Task::KWD));
  SnapshotCopy::copy(saved, &restored);
  restored.scheduler.cycle();
  CHECK(restored.wakeups.hasWakeup(Task::KWD));
}

TEST_CASE("DiskController restored from a snapshot taken while a word time that ended with WDINHIB 1 is pending wakes KWD as the one saved does, at the end of cycle 572 after KCOMM_ clears WDINHIB in cycle 571, as A43 section 2 still holds WDDONE' (216389H sheet 12 A43)") {
  const int            inhibitCycle = 560;
  const int            allowCycle   = 571;
  const unsigned short transferNow  = 04000;
  const unsigned short wdinhib      = 024000;
  DiskRig              saved;
  DiskRig              restored;
  run(saved.scheduler, KSEC_WAKEUP_CYCLE);
  saved.controller.blockKSEC();
  saved.controller.loadKCOMM(transferNow);
  run(saved.scheduler, inhibitCycle - 1 - KSEC_WAKEUP_CYCLE);
  saved.controller.loadKCOMM(wdinhib);
  run(saved.scheduler, allowCycle - inhibitCycle);
  SnapshotCopy::copy(saved, &restored);
  restored.controller.loadKCOMM(transferNow);
  restored.scheduler.cycle();
  CHECK_FALSE(restored.wakeups.hasWakeup(Task::KWD));
  restored.scheduler.cycle();
  CHECK(restored.wakeups.hasWakeup(Task::KWD));
}

static int countKWDWakeups(DiskRig& rig, int cycles) {
  int wakeups = 0;
  for (int cycle = 0; cycle < cycles; cycle++) {
    rig.scheduler.cycle();
    if (rig.wakeups.hasWakeup(Task::KWD)) {
      wakeups++;
      rig.wakeups.removeWakeup(Task::KWD);
    }
  }
  return wakeups;
}

TEST_CASE("DiskController restored from a snapshot taken after SECLATE wakes KWD at each of the sector's word times left, as the one saved (216389H sheet 12 A69, sheet 16 A31 section 1)") {
  const int            firstWordCycle = 563;
  const int            savedCycles    = firstWordCycle + 1;
  const int            sectorCycles   = 19600;
  const unsigned short transferNow    = 04000;
  DiskRig              saved;
  DiskRig              restored;
  saved.scheduler.cycle();
  saved.controller.blockKSEC();
  saved.controller.loadKCOMM(transferNow);
  run(saved.scheduler, firstWordCycle);
  REQUIRE(saved.wakeups.hasWakeup(Task::KWD));
  SnapshotCopy::copy(saved, &restored);
  const int savedWakeups = countKWDWakeups(saved, sectorCycles - savedCycles);
  CHECK(savedWakeups > 0);
  CHECK(countKWDWakeups(restored, sectorCycles - savedCycles) == savedWakeups);
}

TEST_CASE("DiskController restored from a snapshot while the ready one-shot a CLRSTAT triggered runs, the selected drive having no pack, wakes KSEC by ERRWAKE only when the one-shot ends, BLOCKing before it, as the one saved: the one-shot and its end waiting (216389H sheet 16)") {
  const unsigned short a14               = 02;
  const int            savedCycles       = 6000;
  const int            readyOneShotCycle = 12172;
  DiskRig              saved;
  DiskRig              restored;
  saved.controller.loadPack(DiskUnit::DP1, NULL);
  restored.controller.loadPack(DiskUnit::DP1, NULL);
  saved.scheduler.cycle();
  saved.controller.blockKSEC();
  saved.controller.loadKDATA(a14);
  saved.controller.loadKADR(0);
  saved.controller.clrstat();
  saved.controller.blockKSEC();
  run(saved.scheduler, savedCycles);
  SnapshotCopy::copy(saved, &restored);
  saved.controller.blockKSEC();
  restored.controller.blockKSEC();
  run(saved.scheduler, readyOneShotCycle - savedCycles - 1);
  run(restored.scheduler, readyOneShotCycle - savedCycles - 1);
  CHECK(restored.wakeups.highestPriorityTask() == Task::EMULATOR);
  saved.scheduler.cycle();
  restored.scheduler.cycle();
  CHECK(saved.wakeups.highestPriorityTask() == Task::KSEC);
  CHECK(restored.wakeups.highestPriorityTask() == Task::KSEC);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}
