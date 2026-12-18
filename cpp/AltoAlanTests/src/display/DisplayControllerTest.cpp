#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"
#include "display/DisplayController.hpp"
#include "display/FrameBuffer.hpp"
#include "timing/Scheduler.hpp"


static const int FIRST_VERTICAL_SCANLINE_CYCLE = 3912;
static const int VERTICAL_SCANLINE_CYCLES      = 224;
static const int FIRST_VISIBLE_CYCLE           = 11528;
static const int FIRST_WORD_CYCLE              = 11579;
static const int SECOND_WORD_CYCLE             = 11584;
static const int FIRST_FIELD_END_CYCLE         = 106065;
static const int SECOND_FIELD_VISIBLE_CYCLE    = 113681;
static const int CYCLE_LIMIT                   = 1000000;

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

static int runUntilWakeup(Scheduler& scheduler, const PriorityEncoder& wakeups, Task task) {
  int cycles = 0;
  while (!wakeups.hasWakeup(task) && cycles < CYCLE_LIMIT) {
    scheduler.cycle();
    cycles++;
  }
  return cycles;
}

class DisplayRig {
public:
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  DisplayController controller;

  DisplayRig() :
  scheduler(),
  wakeups(),
  controller(&scheduler, &wakeups)
  {
    controller.reset();
  }

  void runTo(int cycle) {
    run(scheduler, cycle);
  }

  const FrameBuffer& frame() const {
    return controller.frameBuffer();
  }

  void acknowledgeScanlineWakeups() {
    wakeups.removeWakeup(Task::MRT);
    wakeups.removeWakeup(Task::CURT);
    wakeups.removeWakeup(Task::DHT);
  }

  void runToNextScanline() {
    acknowledgeScanlineWakeups();
    runUntilWakeup(scheduler, wakeups, Task::CURT);
  }
};

TEST_CASE("DisplayController wakes no display task after reset, and the field is odd (EVENFIELD 0), as ContrAlto 2 resets it") {
  DisplayRig rig;
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(!rig.wakeups.hasWakeup(Task::DVT));
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
  CHECK(!rig.controller.evenfield());
}

TEST_CASE("DisplayController's first vertical blank scanline comes 665 us after reset and wakes MRT, then one every 38.08 us (ContrAlto 2: cycles 3912 and 4136)") {
  DisplayRig rig;
  rig.runTo(FIRST_VERTICAL_SCANLINE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::MRT));
  rig.wakeups.removeWakeup(Task::MRT);
  rig.runTo(VERTICAL_SCANLINE_CYCLES - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::MRT));
}

TEST_CASE("DisplayController ends the vertical blank of an odd field after 35 scanlines: it wakes DHT, DWT and CURT (ContrAlto 2: cycle 11528)") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
}

TEST_CASE("DisplayController removes DWT's wakeup when the FIFO is full: 15 words DDR_ loaded") {
  const int  fullWords = 15;
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  for (int word = 1; word < fullWords; word++) {
    rig.controller.loadDDR(0);
  }
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.controller.loadDDR(0);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController DWT's BLOCK sets DWTBLOCK, which removes DWT's wakeup and wakes DHT while DHTBLOCK is clear") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.wakeups.removeWakeup(Task::DHT);
  rig.controller.blockDWT();
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
  rig.controller.loadDDR(0);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController DHT's BLOCK sets DHTBLOCK: DHT and DWT lose their wakeups, and DWT's BLOCK no longer wakes DHT") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.blockDHT();
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.controller.blockDWT();
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
}

TEST_CASE("DisplayController shows the FIFO's words 3 word times after the horizontal blank, one per 842 ns; an empty FIFO shows white (ContrAlto 2: cycles 11579 and 11584)") {
  const int            firstScanline = 0;
  const unsigned short leftmostBlack = 0100000;
  const unsigned short white         = 0;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.loadDDR(leftmostBlack);
  rig.runTo(FIRST_WORD_CYCLE - FIRST_VISIBLE_CYCLE - 1);
  CHECK(rig.frame().word(firstScanline, 0) != leftmostBlack);
  rig.runTo(1);
  CHECK(rig.frame().word(firstScanline, 0) == leftmostBlack);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(SECOND_WORD_CYCLE - FIRST_WORD_CYCLE);
  CHECK(rig.frame().word(firstScanline, 1) == white);
}

TEST_CASE("DisplayController ends a scanline after its 38 words: it wakes CURT and MRT again, clears DWTBLOCK and the FIFO, and the next scanline of the field is two below") {
  const int            nextScanline = 2;
  const unsigned short black        = 0177777;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.blockDWT();
  rig.controller.loadDDR(black);
  rig.runToNextScanline();
  CHECK(rig.frame().word(0, 0) == black);
  CHECK(rig.wakeups.hasWakeup(Task::MRT));
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runToNextScanline();
  CHECK(rig.frame().word(nextScanline, 0) == 0);
}

TEST_CASE("DisplayController times a visible scanline as ContrAlto 2 does, 234 microcycles: 6084 ns of horizontal blank, the first word 3 word times of 842 ns later and the other 37 one word time apart; that is 10 more than the 224 the manual gives every scanline, which the vertical blank scanlines take (manual 3.1 RCLK, 4.1)") {
  const int  visibleScanlineCycles = 234;
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.runToNextScanline();
  rig.acknowledgeScanlineWakeups();
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == visibleScanlineCycles);
  rig.acknowledgeScanlineWakeups();
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == visibleScanlineCycles);
}

TEST_CASE("DisplayController SETMODE takes effect at the next scanline: BUS[0] low resolution, 19 words of 32 pixels; BUS[1] white on black, the words inverted") {
  const unsigned short lowResInverse = 0140000;
  const unsigned short lowResPair    = 0140000;
  const int            secondLine    = 2;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.setmode(lowResInverse);
  rig.controller.loadDDR(0);
  rig.runToNextScanline();
  CHECK(rig.frame().word(0, 0) == 0);
  rig.controller.loadDDR(077777);
  rig.runToNextScanline();
  CHECK(rig.frame().word(secondLine, 0) == lowResPair);
  CHECK(rig.frame().word(secondLine, 1) == 0);
  CHECK(rig.frame().word(secondLine, FrameBuffer::SCANLINE_WORDS - 1) == 0177777);
}

TEST_CASE("DisplayController draws the cursor at the end of the scanline: CSR_ bits at the X that XPREG_ loaded complemented, both latched at the horizontal blank; only the first load of each per scanline counts") {
  const int            x            = 40;
  const unsigned short cursor       = 0177777;
  const unsigned short ignored      = 1;
  const int            secondLine   = 2;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.loadXPREG((unsigned short) ~x);
  rig.controller.loadCSR(cursor);
  rig.controller.loadXPREG(ignored);
  rig.controller.loadCSR(ignored);
  rig.runToNextScanline();
  CHECK(rig.frame().word(0, 2) == 0377);
  CHECK(rig.frame().word(0, 3) == 0177400);
  rig.runToNextScanline();
  CHECK(rig.frame().word(secondLine, 2) == 0377);
}

TEST_CASE("DisplayController ends the field after scanline 807 or 806: it wakes DVT, removes DHT's and DWT's wakeups, and EVENFIELD flips; the even field ends its vertical blank after 34 scanlines (ContrAlto 2: cycles 106065 and 113681)") {
  DisplayRig rig;
  rig.runTo(FIRST_FIELD_END_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DVT));
  CHECK(!rig.controller.evenfield());
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DVT));
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  CHECK(rig.controller.evenfield());
  rig.wakeups.removeWakeup(Task::DVT);
  rig.runTo(SECOND_FIELD_VISIBLE_CYCLE - FIRST_FIELD_END_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
}

TEST_CASE("DisplayController removes a display task's wakeup, as BLOCK does for MRT, CURT and DVT and their first instruction does for DHT, DVT and CURT") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.removeWakeup(Task::MRT);
  rig.controller.removeWakeup(Task::CURT);
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
}
