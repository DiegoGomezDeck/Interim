#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "display/CURTFunctions.hpp"
#include "display/DHTFunctions.hpp"
#include "display/DVTFunctions.hpp"
#include "display/DWTFunctions.hpp"
#include "display/DisplayTaskFunctions.hpp"
#include "display/DisplayController.hpp"
#include "display/MRTFunctions.hpp"
#include "fakes/MicroWords.hpp"
#include "microcode/Task.hpp"
#include "timing/Scheduler.hpp"


static const int FIRST_VISIBLE_CYCLE     = 11304;
static const int FIRST_DWT_CYCLE         = 11311;
static const int FIRST_VBLANKPULSE_CYCLE = 101807;
static const int NO_MODIFIER             = 0;

class DisplayFunctionsRig {
public:
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  DisplayController controller;
  Registers         registers;

  DisplayFunctionsRig() :
  scheduler(),
  wakeups(),
  controller(&scheduler, &wakeups),
  registers()
  {
    controller.reset();
  }

  void runToFirstVisibleScanline() {
    runTo(FIRST_VISIBLE_CYCLE);
  }

  void runToFirstDWTWakeup() {
    runTo(FIRST_DWT_CYCLE);
  }

  void runTo(int cycles) {
    for (int cycle = 0; cycle < cycles; cycle++) {
      scheduler.cycle();
    }
  }
};

static MicroInstruction instruction(BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2) {
  return MicroInstruction(MicroWords::bs(bs) | MicroWords::f1(f1) | MicroWords::f2(f2));
}

static MicroInstruction f2Instruction(SpecialFunction2 f2) {
  return instruction(BusSource::READ_R, SpecialFunction1::NONE, f2);
}

TEST_CASE("The display tasks' task-specific F2s have the codes of the manual's appendix A: DDR_ 10B for DWT, EVENFIELD 10B and SETMODE 11B for DHT, EVENFIELD 10B for DVT, XPREG_ 10B and CSR_ 11B for CURT") {
  CHECK((int) DWTFunctions::LOAD_DDR == 010);
  CHECK((int) DHTFunctions::EVENFIELD == 010);
  CHECK((int) DHTFunctions::SETMODE == 011);
  CHECK((int) DVTFunctions::EVENFIELD == 010);
  CHECK((int) CURTFunctions::LOAD_XPREG == 010);
  CHECK((int) CURTFunctions::LOAD_CSR == 011);
}

TEST_CASE("Display task functions run the task-specific bus sources, F1s and F2s their tasks do not define as nothing, as the display board decodes only F2=10' and F2=11' with DVTAC', DHTAC' or CURTAC', the control board DDR<- only with DWTAC', and the boards that drive BS 3 and 4 or decode F1 10B-17B only for their own tasks (216339G sheet 9 a50a, a50d, a58c, sheet 11 a50b; 218094B sheet 13 U18; 216389H sheet 17 A57, A3; 216323E sheet 6, sheet 8 @40), where Interim halted: the bus is left undriven, all ones, F1 does nothing, and F2 ORs nothing onto NEXT") {
  const unsigned short   lowRes    = 0100000;
  const unsigned short   allOnes   = 0177777;
  const SpecialFunction1 f1s[8]    = {SpecialFunction1::TASK_SPECIFIC_10, SpecialFunction1::TASK_SPECIFIC_11, SpecialFunction1::TASK_SPECIFIC_12, SpecialFunction1::TASK_SPECIFIC_13, SpecialFunction1::TASK_SPECIFIC_14, SpecialFunction1::TASK_SPECIFIC_15, SpecialFunction1::TASK_SPECIFIC_16, SpecialFunction1::TASK_SPECIFIC_17};
  const BusSource        bss[2]    = {BusSource::TASK_SPECIFIC_3, BusSource::TASK_SPECIFIC_4};
  DisplayFunctionsRig    rig;
  DWTFunctions           dwt(&rig.controller);
  DHTFunctions           dht(&rig.controller);
  DVTFunctions           dvt(&rig.controller);
  CURTFunctions          curt(&rig.controller);
  MRTFunctions           mrt(&rig.controller);
  DisplayTaskFunctions*  tasks[5]  = {&dwt, &dht, &dvt, &curt, &mrt};
  for (DisplayTaskFunctions* task : tasks) {
    for (const BusSource bs : bss) {
      CHECK(task->isEmulated(instruction(bs, SpecialFunction1::NONE, SpecialFunction2::NONE)));
      CHECK(task->executeBS(instruction(bs, SpecialFunction1::NONE, SpecialFunction2::NONE), &rig.registers) == allOnes);
    }
    for (const SpecialFunction1 f1 : f1s) {
      CHECK(task->isEmulated(instruction(BusSource::READ_R, f1, SpecialFunction2::NONE)));
      task->executeF1(f1, allOnes);
    }
    CHECK(task->isEmulated(f2Instruction(SpecialFunction2::TASK_SPECIFIC_17)));
    CHECK(task->executeF2(f2Instruction(SpecialFunction2::TASK_SPECIFIC_17), lowRes, &rig.registers) == NO_MODIFIER);
  }
  CHECK(dht.executeF2(f2Instruction(SpecialFunction2::TASK_SPECIFIC_12), lowRes, &rig.registers) == NO_MODIFIER);
  CHECK(mrt.executeF2(f2Instruction(SpecialFunction2::TASK_SPECIFIC_10), lowRes, &rig.registers) == NO_MODIFIER);
  CHECK(dwt.isEmulated(instruction(BusSource::READ_MD, SpecialFunction1::BLOCK, DWTFunctions::LOAD_DDR)));
}

TEST_CASE("Display task functions read R by the instruction's RSELECT") {
  const int           rsel = 7;
  DisplayFunctionsRig rig;
  DWTFunctions        dwt(&rig.controller);
  CHECK(dwt.rsel(MicroInstruction(MicroWords::rsel(rsel)), rig.registers) == rsel);
}

TEST_CASE("Display task functions gate no F1 source onto the BUS: all ones, which the AND of the sources leaves as it is") {
  const unsigned short allOnes = 0177777;
  DisplayFunctionsRig  rig;
  CURTFunctions        curt(&rig.controller);
  CHECK(curt.busAND(instruction(BusSource::READ_R, SpecialFunction1::TASK, CURTFunctions::LOAD_XPREG)) == allOnes);
}

TEST_CASE("DWTFunctions DDR_ loads the BUS into the display FIFO: FIFOFULL removes DWT's wakeup after 15 words, at the DCARC that ends the microcycle (216339G sheet 7 a18b)") {
  const int           fullWords = 15;
  DisplayFunctionsRig rig;
  DWTFunctions        dwt(&rig.controller);
  rig.runToFirstDWTWakeup();
  for (int word = 0; word < fullWords; word++) {
    CHECK(dwt.executeF2(f2Instruction(DWTFunctions::LOAD_DDR), 0, &rig.registers) == NO_MODIFIER);
  }
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DWTFunctions BLOCK sets DWTBLOCK, which wakes DHT; DWT keeps its wakeup across a task switch") {
  DisplayFunctionsRig rig;
  DWTFunctions        dwt(&rig.controller);
  rig.runToFirstDWTWakeup();
  dwt.switchedTo();
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.wakeups.removeWakeup(Task::DHT);
  dwt.block();
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DHTFunctions EVENFIELD ORs 1 into NEXT in the even field; SETMODE ORs BUS[0] (low resolution) into NEXT") {
  const unsigned short lowRes = 0100000;
  DisplayFunctionsRig  rig;
  DHTFunctions         dht(&rig.controller);
  CHECK(dht.executeF2(f2Instruction(DHTFunctions::EVENFIELD), 0, &rig.registers) == NO_MODIFIER);
  CHECK(dht.executeF2(f2Instruction(DHTFunctions::SETMODE), lowRes, &rig.registers) == 1);
  CHECK(dht.executeF2(f2Instruction(DHTFunctions::SETMODE), 0, &rig.registers) == NO_MODIFIER);
}

TEST_CASE("DHTFunctions loses DHT's wakeup when DHT starts running, and its BLOCK sets DHTBLOCK, which keeps DWT asleep") {
  DisplayFunctionsRig rig;
  DHTFunctions        dht(&rig.controller);
  rig.runToFirstDWTWakeup();
  dht.switchedTo();
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  dht.block();
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DVTFunctions EVENFIELD tells the field; DVT loses its wakeup when it starts running and when it blocks") {
  DisplayFunctionsRig rig;
  DVTFunctions        dvt(&rig.controller);
  CHECK(dvt.executeF2(f2Instruction(DVTFunctions::EVENFIELD), 0, &rig.registers) == NO_MODIFIER);
  rig.wakeups.assertWakeup(Task::DVT);
  dvt.switchedTo();
  CHECK(!rig.wakeups.hasWakeup(Task::DVT));
  rig.wakeups.assertWakeup(Task::DVT);
  dvt.block();
  CHECK(!rig.wakeups.hasWakeup(Task::DVT));
}

TEST_CASE("CURTFunctions XPREG_ and CSR_ load the cursor position and bits the next scanline shows; CURT loses its wakeup at the DCARC that ends the microcycle it starts running in, as CURT running clears the latch a30c/a30d and the 74174 a18f registers it (216339G sheet 7 a30c, a30d, a18f)") {
  const int            x             = 0;
  const unsigned short cursor        = 0177777;
  const int            firstScanline = 1;
  DisplayFunctionsRig  rig;
  CURTFunctions        curt(&rig.controller);
  rig.runToFirstVisibleScanline();
  CHECK(curt.executeF2(f2Instruction(CURTFunctions::LOAD_XPREG), (unsigned short) ~x, &rig.registers) == NO_MODIFIER);
  CHECK(curt.executeF2(f2Instruction(CURTFunctions::LOAD_CSR), cursor, &rig.registers) == NO_MODIFIER);
  curt.switchedTo();
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
  while (!rig.wakeups.hasWakeup(Task::CURT)) {
    rig.scheduler.cycle();
  }
  CHECK(rig.controller.frameBuffer().word(firstScanline, 0) == cursor);
}

TEST_CASE("CURTFunctions BLOCK sets the CURT block latch, which holds CURT's wakeups off, those of every CLRBUF too, until VBLANKPULSE resets it as the field ends, 7 microcycles after the CLRBUF that ends the field, and CURT wakes from the latch a30c/a30d that CLRBUF set (216339G sheet 7 a40c, a40d, a30c, a30d, a18f; sheet 12 a56a) (cycle 101807; Interim c6241032 101808; Interim 3f3aaaf: BLOCK only removed the wakeup, and the next scanline woke CURT again, 403 times before the field end)") {
  DisplayFunctionsRig rig;
  CURTFunctions       curt(&rig.controller);
  int                 curtWakeups = 0;
  rig.runToFirstVisibleScanline();
  curt.block();
  for (int cycle = FIRST_VISIBLE_CYCLE; cycle < FIRST_VBLANKPULSE_CYCLE - 1; cycle++) {
    rig.scheduler.cycle();
    if (rig.wakeups.hasWakeup(Task::CURT)) {
      rig.wakeups.removeWakeup(Task::CURT);
      curtWakeups++;
    }
  }
  CHECK(curtWakeups == 0);
  rig.scheduler.cycle();
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
}

TEST_CASE("MRTFunctions BLOCK removes MRT's wakeup, which a task switch to MRT keeps") {
  DisplayFunctionsRig rig;
  MRTFunctions        mrt(&rig.controller);
  rig.wakeups.assertWakeup(Task::MRT);
  mrt.switchedTo();
  CHECK(rig.wakeups.hasWakeup(Task::MRT));
  mrt.block();
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
}
