#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "display/DisplayController.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/MRTWakeupObserverSpy.hpp"
#include "microcode/Task.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/AltoTiming.hpp"
#include "timing/Scheduler.hpp"

#include <memory>


static const int FIRST_VERTICAL_SCANLINE_CYCLE = 3912;
static const int SCANLINE_CYCLES               = 224;
static const int FIRST_VISIBLE_CYCLE           = 11304;
static const int FIRST_DWT_CYCLE               = 11311;
static const int FIRST_WORD_CYCLE              = 11347;
static const int SECOND_WORD_CYCLE             = 11351;
static const int FIRST_SCANLINE_END_CYCLE      = 11528;
static const int FIRST_EVENFIELD_CYCLE         = 101695;
static const int FIRST_FIELD_END_CYCLE         = 101800;
static const int FIRST_VBLANKPULSE_CYCLE       = 101807;
static const int SECOND_FIELD_VISIBLE_CYCLE    = 109192;
static const int SECOND_FIELD_DWT_CYCLE        = 109199;
static const int CYCLE_LIMIT                   = 1000000;
static const int FIRST_SCANLINE                = 1;
static const int SECOND_SCANLINE               = 3;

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
    controller.registerEvents();
  }

  void saveTo(SnapshotWriter* writer) const {
    scheduler.saveTo(writer);
    wakeups.saveTo(writer);
    controller.saveTo(writer);
  }

  void restoreFrom(SnapshotReader* reader) {
    scheduler.restoreFrom(reader);
    wakeups.restoreFrom(reader);
    controller.restoreFrom(reader);
  }

  void runServingDWT(int cycles, unsigned short* nextWord) {
    for (int cycle = 0; cycle < cycles; cycle++) {
      scheduler.cycle();
      if (wakeups.hasWakeup(Task::DWT)) {
        controller.loadDDR(*nextWord);
        *nextWord = (unsigned short) (*nextWord * 5 + 1);
      }
      if (wakeups.hasWakeup(Task::MRT)) {
        acknowledgeScanlineWakeups();
      }
    }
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

  int countWakeupsToFieldEnd(Task task) {
    const bool field       = controller.evenfield();
    int        taskWakeups = 0;
    while (controller.evenfield() == field) {
      scheduler.cycle();
      if (wakeups.hasWakeup(task)) {
        wakeups.removeWakeup(task);
        taskWakeups++;
      }
    }
    return taskWakeups;
  }

  int runWhileEvenfieldIs(bool field) {
    int cycles = 0;
    while (controller.evenfield() == field) {
      scheduler.cycle();
      cycles++;
    }
    return cycles;
  }

  int takeMRTWakeup() {
    if (!wakeups.hasWakeup(Task::MRT)) {
      return 0;
    }
    wakeups.removeWakeup(Task::MRT);
    return 1;
  }

  int countMRTWakeupsFromDVTToFirstWord() {
    wakeups.removeWakeup(Task::DVT);
    while (!wakeups.hasWakeup(Task::DVT)) {
      wakeups.removeWakeup(Task::MRT);
      wakeups.removeWakeup(Task::CURT);
      scheduler.cycle();
    }
    int mrtWakeups = takeMRTWakeup();
    while (!wakeups.hasWakeup(Task::DWT)) {
      scheduler.cycle();
      mrtWakeups += takeMRTWakeup();
    }
    for (int cycle = FIRST_DWT_CYCLE; cycle < FIRST_WORD_CYCLE; cycle++) {
      scheduler.cycle();
      mrtWakeups += takeMRTWakeup();
    }
    return mrtWakeups;
  }
};

TEST_CASE("DisplayController wakes MRT once a scan-line, every AltoTiming::MRT_WAKEUP_CYCLES: the 38.08 us of a scan-line are 224 cycles of 170 ns") {
  const int  lines = 100;
  DisplayRig rig;
  runUntilWakeup(rig.scheduler, rig.wakeups, Task::MRT);
  for (int line = 0; line < lines; line++) {
    rig.wakeups.removeWakeup(Task::MRT);
    CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::MRT) == (int) AltoTiming::MRT_WAKEUP_CYCLES);
  }
  CHECK((int) AltoTiming::MRT_WAKEUP_CYCLES == 224);
}

TEST_CASE("DisplayController wakes no display task after reset, and the field is odd (EVENFIELD 0), as ContrAlto 2 resets it") {
  DisplayRig rig;
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(!rig.wakeups.hasWakeup(Task::DVT));
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
  CHECK(!rig.controller.evenfield());
}

TEST_CASE("DisplayController's first vertical blank scanline comes 665 us after reset and its CLRBUF wakes CURT, then one every 38.08 us (cycles 3912 and 4136; ContrAlto 2 and Interim 685c2bc woke MRT there)") {
  DisplayRig rig;
  rig.runTo(FIRST_VERTICAL_SCANLINE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
  rig.wakeups.removeWakeup(Task::CURT);
  rig.runTo(SCANLINE_CYCLES - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
}

TEST_CASE("DisplayController wakes MRT at the falling edge of HSYNC, 4 sync states (037, 000, 001, 002: 4.76 us, 28 microcycles) after CLRBUF wakes CURT, once every scanline: SWAKMRT is the one-cycle pulse of 74109 a8b, J = K' = HSYN, clocked by DCARC', and 74174 a18g (216339G sheet 12 a8b, a18g, a21c; patent 4103331 FIG. 7) (cycles 3940 and 4164; Interim 685c2bc woke MRT with CLRBUF, cycles 3912 and 4136)") {
  const int  hsyncCycles = 28;
  DisplayRig rig;
  rig.runTo(FIRST_VERTICAL_SCANLINE_CYCLE);
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::MRT) == hsyncCycles);
  rig.wakeups.removeWakeup(Task::MRT);
  rig.wakeups.removeWakeup(Task::CURT);
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == SCANLINE_CYCLES - hsyncCycles);
  CHECK(!rig.wakeups.hasWakeup(Task::MRT));
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::MRT) == hsyncCycles);
}

TEST_CASE("DisplayController tells its MRT wakeup observer of every MRT wakeup, the SWAKMRT tick the Ethernet countdown wakeup EWFCT waits for (manual 7.2, 7.3 EWFCT)") {
  const int            frameCycles = 2 * AltoTiming::FIELD_CYCLES;
  int                  mrtWakeups  = 0;
  DisplayRig           rig;
  MRTWakeupObserverSpy observer;
  rig.controller.connectMRTWakeupObserver(&observer);
  rig.runTo(FIRST_VERTICAL_SCANLINE_CYCLE - 1);
  CHECK(observer.wakeups() == 0);
  for (int cycle = 0; cycle < frameCycles; cycle++) {
    rig.runTo(1);
    if (rig.wakeups.hasWakeup(Task::MRT)) {
      mrtWakeups++;
      rig.wakeups.removeWakeup(Task::MRT);
    }
  }
  CHECK(mrtWakeups > 0);
  CHECK(observer.wakeups() == mrtWakeups);
}

TEST_CASE("DisplayController ends the vertical blank of an odd field after 34 scanlines, as PROM DISPL.A66 blanks the odd field, HLC1024 1, from HLC 1024 to 1091, 68 half scanlines: its CLRBUF wakes CURT, and VBLANK' rising one sync state (037: 1.19 us, 7 microcycles) later wakes DWT, as preWake = NAND(DWTCN, STOPWAKE', VBLANK') and a56a registers DISPL.A66's VBLANK' at the end of state 037; neither wakes DHT, which only VBLANKPULSE and DWT's BLOCK wake (216339G sheet 7 a19a, a19c, a59b; sheet 12 a66, a56a) (cycles 11304 and 11311; ContrAlto 2 blanks 35; Interim 685c2bc woke DHT too; Interim 5d0f9015 woke DWT at 11304)") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
  rig.runTo(FIRST_DWT_CYCLE - FIRST_VISIBLE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
}

TEST_CASE("DisplayController gates DWT's wakeup with VBLANK' all through the vertical blank: DWT does not wake there, though every CLRBUF sets DWTCN and empties the buffer below STOPWAKE, as preWake = NAND(DWTCN, STOPWAKE', VBLANK') (216339G sheet 7 a19c, a59b) (Interim 5d0f9015 had no VBLANK' gate, and a DDR_ in the vertical blank woke DWT)") {
  DisplayRig rig;
  int        dwtWakeups = 0;
  rig.runTo(FIRST_VBLANKPULSE_CYCLE);
  rig.controller.loadDDR(0);
  for (int cycle = FIRST_VBLANKPULSE_CYCLE; cycle < SECOND_FIELD_DWT_CYCLE - 1; cycle++) {
    rig.runTo(1);
    if (rig.wakeups.hasWakeup(Task::DWT)) {
      rig.wakeups.removeWakeup(Task::DWT);
      dwtWakeups++;
    }
  }
  CHECK(dwtWakeups == 0);
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController lets the CLRBUF that ends the field wake DWT, as every CLRBUF sets DWTCN and empties the buffer, until VBLANK' falls one sync state (037: 1.19 us, 7 microcycles) later, with VBLANKPULSE (216339G sheet 7 a19c, a59b; sheet 12 a66, a56a) (cycles 101800 to 101807; Interim c6241032 101801 to 101808; Interim 5d0f9015 removed DWT's wakeup at 101801)") {
  const int  fullWords = 12;
  DisplayRig rig;
  rig.runTo(FIRST_FIELD_END_CYCLE - 2);
  for (int word = 0; word < fullWords; word++) {
    rig.controller.loadDDR(0);
  }
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(FIRST_VBLANKPULSE_CYCLE - FIRST_FIELD_END_CYCLE - 1);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController removes DWT's wakeup at 12 words DDR_ loaded, STOPWAKE in the DISPL.A38 PROM, at the DCARC that ends the DDR_'s microcycle, as the 74174 a18b registers preWake into WAKEDWT' on DCARC (216339G sheet 7 a18b; sheet 8 a38) (unpatched ContrAlto 2 and Interim 76acc80f removed it within the DDR_'s microcycle)") {
  const int  fullWords = 12;
  DisplayRig rig;
  rig.runTo(FIRST_DWT_CYCLE);
  for (int word = 1; word < fullWords; word++) {
    rig.controller.loadDDR(0);
  }
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.controller.loadDDR(0);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController moves a word from the RAM into the intermediate buffer at the DCARC that ends a microcycle with no DDR_, and STOPWAKE counts only the words left in the RAM, so DWT stays awake until 12 words more wait behind the one in the intermediate buffer: UNLOAD = IBEMPTY and MBEMPTY' and no DDR_, LOADIB' = NAND(UNLOAD, DCARC), and DISPL.A38 gives STOPWAKE' from the counters RA and WA of the RAM alone (216339G sheet 8 a8a, a46b, a36, a37, a38, the 3404 intermediate buffer; patent 4103331 FIG. 10) (unpatched ContrAlto 2 and Interim c6241032 removed DWT's wakeup at 12 words, the buffer holding no word apart)") {
  const int  fullWords = 12;
  DisplayRig rig;
  rig.runTo(FIRST_DWT_CYCLE);
  rig.controller.loadDDR(0);
  rig.runTo(2);
  for (int word = 1; word < fullWords; word++) {
    rig.controller.loadDDR(0);
  }
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.controller.loadDDR(0);
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController keeps a word in the RAM while every microcycle has a DDR_, as UNLOAD needs a microcycle with no DDR_ (216339G sheet 8 a46b; patent 4103331 FIG. 10): 12 words loaded in two microcycles that both have a DDR_ fill the RAM to STOPWAKE") {
  const int  fullWords = 12;
  DisplayRig rig;
  rig.runTo(FIRST_DWT_CYCLE);
  rig.controller.loadDDR(0);
  rig.runTo(1);
  for (int word = 1; word < fullWords; word++) {
    rig.controller.loadDDR(0);
  }
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController's CLRBUF empties the intermediate buffer with the RAM, as CLRBUF' sets IBEMPTY through a8a (216339G sheet 8 a8a, a36, a37): a word moved there in the scanline before does not show") {
  const unsigned short black = 0177777;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE - 3);
  rig.controller.loadDDR(black);
  rig.runTo(2);
  rig.runTo(FIRST_WORD_CYCLE - FIRST_VISIBLE_CYCLE + 1);
  CHECK(rig.frame().word(FIRST_SCANLINE, 0) == 0);
}

TEST_CASE("DisplayController DWT's BLOCK sets DWTBLOCK, which wakes DHT at once while DHTBLOCK is clear and removes DWT's wakeup at the DCARC that ends the BLOCK's microcycle, as WAKEDHT' comes from the latch a19a and WAKEDWT' through the 74174 a18b (216339G sheet 7 a19a, a19c, a18b) (unpatched ContrAlto 2 and Interim 76acc80f removed DWT's wakeup within the BLOCK's microcycle)") {
  DisplayRig rig;
  rig.runTo(FIRST_DWT_CYCLE);
  rig.wakeups.removeWakeup(Task::DHT);
  rig.controller.blockDWT();
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.controller.loadDDR(0);
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController DHT's BLOCK sets DHTBLOCK: DHT loses its wakeup at once and DWT at the DCARC that ends the BLOCK's microcycle, through the 74174 a18b, and DWT's BLOCK no longer wakes DHT (216339G sheet 7 a19a, a19b, a19c, a18b) (unpatched ContrAlto 2 and Interim 76acc80f removed DWT's wakeup within the BLOCK's microcycle)") {
  DisplayRig rig;
  rig.runTo(FIRST_DWT_CYCLE);
  rig.controller.blockDHT();
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.controller.blockDWT();
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
}

TEST_CASE("DisplayController shows word 0 from the first bit clock after HBLANK falls, 6 sync states (037 to 004: 7.14 us, 42 microcycles) after CLRBUF, and word 1 one word time later, as a64 registers DISPL.A63's HBLANK for states 037 to 004 and the shift register loads a word at the first BITCLK after CLR' rises and every 16 BITCLKs from there (216339G sheet 12 a63, a64; sheet 8 a45a, a45b, a39a; sheet 9 a44b); an empty FIFO shows white (cycles 11347 and 11351; Interim c6241032 11356 and 11361, one word time after a horizontal blank of 46.74 microcycles)") {
  const unsigned short leftmostBlack = 0100000;
  const unsigned short white         = 0;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.loadDDR(leftmostBlack);
  rig.runTo(FIRST_WORD_CYCLE - FIRST_VISIBLE_CYCLE - 1);
  CHECK(rig.frame().word(FIRST_SCANLINE, 0) != leftmostBlack);
  rig.runTo(1);
  CHECK(rig.frame().word(FIRST_SCANLINE, 0) == leftmostBlack);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(SECOND_WORD_CYCLE - FIRST_WORD_CYCLE);
  CHECK(rig.frame().word(FIRST_SCANLINE, 1) == white);
}

TEST_CASE("DisplayController shows a word every 16 bit clocks, 793 ns, as PROM DISPL.A63 clocks 24 bit clocks in 7 microcycles: the 38th word 37 word times, 172 microcycles, after the first (216339G sheet 8 a45a, a45b; sheet 13 a78, a79) (Interim c6241032 173, the 38th word ending the scanline)") {
  const int            lastWordCycles = 172;
  const unsigned short leftmostBlack  = 0100000;
  DisplayRig           rig;
  rig.runTo(FIRST_WORD_CYCLE);
  int cycles = 0;
  while (rig.frame().word(FIRST_SCANLINE, FrameBuffer::SCANLINE_WORDS - 1) != leftmostBlack && cycles < SCANLINE_CYCLES) {
    if (rig.wakeups.hasWakeup(Task::DWT)) {
      rig.controller.loadDDR(leftmostBlack);
    }
    rig.runTo(1);
    cycles++;
  }
  CHECK(cycles == lastWordCycles);
}

TEST_CASE("DisplayController ends every scanline with CLRBUF 224 microcycles, 32 sync states, after the CLRBUF before, the first visible scanline too, as CLRBUF = NAND(SCANEND, DCLK) comes in state 036 of every scanline whatever the words do (216339G sheet 7 a29d; sheet 12 a63; sheet 13 a78, a79) (cycle 11528; Interim c6241032 ended a scanline after its 38th word, 225 microcycles after the vertical blank's last CLRBUF, at 11529, as its horizontal blank lost the skew of its event)") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.acknowledgeScanlineWakeups();
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == SCANLINE_CYCLES);
}

TEST_CASE("DisplayController shows the first field after reset, the odd one, on scanlines 1, 3, 5, as every odd field after it (EVENFIELD 0 is HLC1024 1, the field PROM DISPL.A66 blanks 34 lines and shows on the odd scanlines: 216339G sheet 9 a50d, sheet 12 a66; no reset reaches the display board)") {
  const int            scanlines    = 3;
  const unsigned short word         = 0123456;
  const unsigned short powerUpBlack = 0177777;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  for (int scanline = 0; scanline < scanlines; scanline++) {
    rig.controller.loadDDR(word);
    rig.runToNextScanline();
  }
  CHECK_FALSE(rig.controller.evenfield());
  for (int scanline = 0; scanline < scanlines; scanline++) {
    CHECK(rig.frame().word(2 * scanline + 1, 0) == word);
    CHECK(rig.frame().word(2 * scanline, 0) == powerUpBlack);
  }
}

TEST_CASE("DisplayController ends a scanline after its 38 words: it wakes CURT again, clears DWTBLOCK and the FIFO, and the next scanline of the field is two below") {
  const unsigned short black = 0177777;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.blockDWT();
  rig.controller.loadDDR(black);
  rig.runToNextScanline();
  CHECK(rig.frame().word(FIRST_SCANLINE, 0) == black);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  rig.runToNextScanline();
  CHECK(rig.frame().word(SECOND_SCANLINE, 0) == 0);
}

TEST_CASE("DisplayController empties the FIFO before it decides DWT's wakeup at the end of a scanline, so a FIFO full at the 38th word still wakes DWT: the hardware sets the buffer empty and clears the DWT block flip-flop at the beginning of horizontal retrace (manual 4.2), as PROM DISPL.A63 empties it in state 37 and DWT wakes from state 0 (ContrAlto 2 checks the wakeup before it clears the buffer)") {
  const int  lastWordCycle = FIRST_SCANLINE_END_CYCLE;
  const int  fullWords     = 12;
  DisplayRig rig;
  rig.runTo(lastWordCycle - 2);
  for (int word = 0; word < fullWords; word++) {
    rig.controller.loadDDR(0);
  }
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
}

TEST_CASE("DisplayController times every visible scanline in 224 microcycles, as the vertical blank scanlines: the manual's scanline of 38.08 us (manual 3.1 RCLK, 4.1), PROM DISPL.A63's 32 states of 24 bit clocks, 7 microcycles each") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.runToNextScanline();
  rig.acknowledgeScanlineWakeups();
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == SCANLINE_CYCLES);
  rig.acknowledgeScanlineWakeups();
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == SCANLINE_CYCLES);
}

TEST_CASE("DisplayController times a low resolution scanline in 224 microcycles too: its 19 words of 32 bit clocks start one of their word times after the horizontal blank ends, as the high resolution words do") {
  const unsigned short lowRes = 0100000;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.setmode(lowRes);
  rig.runToNextScanline();
  rig.acknowledgeScanlineWakeups();
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == SCANLINE_CYCLES);
}

TEST_CASE("DisplayController SETMODE takes effect at the next scanline: BUS[0] low resolution, 19 words of 32 pixels; BUS[1] white on black, the words inverted") {
  const unsigned short lowResInverse = 0140000;
  const unsigned short lowResPair    = 0140000;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.setmode(lowResInverse);
  rig.controller.loadDDR(0);
  rig.runToNextScanline();
  CHECK(rig.frame().word(FIRST_SCANLINE, 0) == 0);
  rig.controller.loadDDR(077777);
  rig.runToNextScanline();
  CHECK(rig.frame().word(SECOND_SCANLINE, 0) == lowResPair);
  CHECK(rig.frame().word(SECOND_SCANLINE, 1) == 0);
  CHECK(rig.frame().word(SECOND_SCANLINE, FrameBuffer::SCANLINE_WORDS - 1) == 0177777);
}

TEST_CASE("DisplayController shows the field's first scanline in the mode SETMODE loaded in the vertical blank, as DHT does when VBLANKPULSE wakes it: every CLRBUF, those of the vertical blank scanlines too, copies the mode latch a47 into a34c (216339G sheet 9 a47, a34c WE2' = CLRBUF'; sheet 7) (Interim 685c2bc showed it in the last scanline's mode)") {
  const unsigned short whiteOnBlack = 040000;
  const unsigned short black        = 0177777;
  const int            firstLine    = 0;
  DisplayRig           rig;
  rig.runTo(FIRST_FIELD_END_CYCLE);
  rig.controller.setmode(whiteOnBlack);
  rig.runTo(SECOND_FIELD_VISIBLE_CYCLE - FIRST_FIELD_END_CYCLE);
  rig.runToNextScanline();
  CHECK(rig.frame().word(firstLine, 0) == black);
  CHECK(rig.frame().word(firstLine, FrameBuffer::SCANLINE_WORDS - 1) == black);
}

TEST_CASE("DisplayController draws the cursor at the end of the scanline, CSR_ bits at the X that XPREG_ loaded complemented, from the last load of each: XPREG_ and CSR_ load the X counter and the cursor shift register at once, with no latch, so a second load replaces the first (216339C/G sheet 11 a16, a27, a26, a17, a28) (unpatched ContrAlto 2 and Interim 5d0f9015 kept the first load of each per scanline, latched at the horizontal blank)") {
  const int            x             = 32;
  const unsigned short cursor        = 0177777;
  const int            replacedX     = 40;
  const unsigned short replaced      = 1;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.loadXPREG((unsigned short) ~replacedX);
  rig.controller.loadCSR(replaced);
  rig.controller.loadXPREG((unsigned short) ~x);
  rig.controller.loadCSR(cursor);
  rig.runToNextScanline();
  CHECK(rig.frame().word(FIRST_SCANLINE, 2) == cursor);
  CHECK(rig.frame().word(FIRST_SCANLINE, 3) == 0);
  rig.runToNextScanline();
  CHECK(rig.frame().word(SECOND_SCANLINE, 2) == cursor);
}

TEST_CASE("DisplayController takes the cursor X from BUS[6-15] alone, the 10 bits the X counter loads, so an X of 1024 or more draws the cursor at X - 1024: the counter stops at 1024, XPPOS, where the cursor shows (216339C/G sheet 11 a16, a27, a26: top two bits 0) (unpatched ContrAlto 2 and Interim 5d0f9015 complemented all 16 bits and hid the cursor at X 1056)") {
  const int            x       = 1024 + 32;
  const unsigned short cursor  = 0177777;
  DisplayRig           rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.loadXPREG((unsigned short) ~x);
  rig.controller.loadCSR(cursor);
  rig.runToNextScanline();
  CHECK(rig.frame().word(FIRST_SCANLINE, 2) == cursor);
}

TEST_CASE("DisplayController takes the cursor CURT loads in a vertical blank scanline there, so the loads at the CLRBUF that ends the vertical blank, not those of an earlier blank scanline, give the field's first scanline its cursor: XPREG_ and CSR_ load the X counter and the cursor shift register themselves, whatever the scanline (216339G sheet 11 a16, a27, a26, a17, a28) (Interim 3f3aaaf kept the earlier blank scanline's loads, the first since the last horizontal blank)") {
  const int            x          = 40;
  const unsigned short cursor     = 0177777;
  const unsigned short noCursor   = 0;
  DisplayRig           rig;
  rig.runTo(FIRST_VERTICAL_SCANLINE_CYCLE);
  rig.controller.loadXPREG((unsigned short) ~0);
  rig.controller.loadCSR(noCursor);
  rig.runTo(FIRST_VISIBLE_CYCLE - FIRST_VERTICAL_SCANLINE_CYCLE);
  rig.controller.loadXPREG((unsigned short) ~x);
  rig.controller.loadCSR(cursor);
  rig.runToNextScanline();
  CHECK(rig.frame().word(FIRST_SCANLINE, 2) == 0377);
  CHECK(rig.frame().word(FIRST_SCANLINE, 3) == 0177400);
}

TEST_CASE("DisplayController ends the field after scanline 807 or 806: VBLANKPULSE wakes DHT at the beginning of the field (manual 4.2; 216339G sheet 7 a19a) and DWT loses its wakeup as VBLANK' falls; the even field ends its vertical blank after 33 scanlines, as PROM DISPL.A66 blanks the even field, HLC1024 0, from HLC 150 to 215, 66 half scanlines, VBLANK' rising one sync state after its CLRBUF to wake DWT and not DHT again (216339G sheet 7 a59b; sheet 12 a66, a56a) (cycles 101800, VBLANKPULSE 101807 and 109199; Interim c6241032 101801, 101808 and 109200; Interim 685c2bc removed DHT's wakeup at the field end and woke it at 109193; Interim 5d0f9015 woke DWT at 109193)") {
  DisplayRig rig;
  rig.runTo(FIRST_FIELD_END_CYCLE - 1);
  rig.wakeups.removeWakeup(Task::DHT);
  rig.runTo(FIRST_VBLANKPULSE_CYCLE - FIRST_FIELD_END_CYCLE);
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.wakeups.removeWakeup(Task::DHT);
  rig.runTo(SECOND_FIELD_DWT_CYCLE - FIRST_VBLANKPULSE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DWT));
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
}

TEST_CASE("DisplayController flips EVENFIELD in the field's last visible scanline, at the end of its sync state 017, 15 sync states (020 to 036: 17.85 us, 105 microcycles) before the CLRBUF that ends the field: EVENFIELD is HLC1024, the top bit of the 9316 line counter, which steps at the end of state 017 from 1023 to 1024 or loads 150 at 1899 (216339G sheet 9 a50d; sheet 12 a65, a67, a75, a76), so the even field, HLC1024 0, lasts the 874 half scanlines from HLC 150 to 1023, 97888 microcycles, and the odd field the 876 from 1024 to 1899, 98112 (cycle 101695; Interim c6241032 101696; Interim 5d0f9015 flipped it with that CLRBUF, cycle 101801)") {
  const int  evenFieldCycles = 97888;
  const int  oddFieldCycles  = 98112;
  DisplayRig rig;
  rig.runTo(FIRST_EVENFIELD_CYCLE - 1);
  CHECK(!rig.controller.evenfield());
  rig.runTo(1);
  CHECK(rig.controller.evenfield());
  CHECK(rig.runWhileEvenfieldIs(true) == evenFieldCycles);
  CHECK(rig.runWhileEvenfieldIs(false) == oddFieldCycles);
}

TEST_CASE("DisplayController's VBLANKPULSE clears DHTBLOCK as the field ends (216339G sheet 7 a19b): DHT's BLOCK in one field holds DHT off only until then, and DWT's BLOCK wakes DHT again (Interim 685c2bc cleared it as the vertical blank ended)") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.blockDHT();
  rig.runTo(FIRST_VBLANKPULSE_CYCLE - FIRST_VISIBLE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
  rig.wakeups.removeWakeup(Task::DHT);
  rig.controller.blockDWT();
  CHECK(rig.wakeups.hasWakeup(Task::DHT));
}

TEST_CASE("DisplayController keeps DHTBLOCK set by DHT's BLOCK in the vertical blank through the field, so DWT does not wake as the vertical blank ends: only VBLANKPULSE clears it (216339G sheet 7 a19b, a19c; manual 4.2, DHT blocks until the next field) (Interim 685c2bc cleared it as the vertical blank ended)") {
  DisplayRig rig;
  rig.runTo(FIRST_VBLANKPULSE_CYCLE);
  rig.controller.blockDHT();
  rig.runTo(SECOND_FIELD_DWT_CYCLE - FIRST_VBLANKPULSE_CYCLE);
  CHECK(!rig.wakeups.hasWakeup(Task::DWT));
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
}

TEST_CASE("DisplayController wakes MRT once every scanline, the last visible scanline of the field too: RCLK wakes MRT every 38.08 us (manual 3.1, appendix D) and PROM DISPL.A63 never stops at the field end, so the even field wakes it 33 + 404 times, the odd field 34 + 404, the 875 scanlines of a frame") {
  const int  evenFieldScanlines = 33 + 404;
  const int  oddFieldScanlines  = 34 + 404;
  const int  frameScanlines     = 875;
  DisplayRig rig;
  rig.runTo(FIRST_FIELD_END_CYCLE);
  rig.wakeups.removeWakeup(Task::MRT);
  const int  evenFieldWakeups   = rig.countWakeupsToFieldEnd(Task::MRT);
  const int  oddFieldWakeups    = rig.countWakeupsToFieldEnd(Task::MRT);
  CHECK(evenFieldWakeups == evenFieldScanlines);
  CHECK(oddFieldWakeups == oddFieldScanlines);
  CHECK(evenFieldWakeups + oddFieldWakeups == frameScanlines);
}

TEST_CASE("DisplayController wakes CURT at every CLRBUF, those of the vertical blank scanlines and of the scanline that ends the field too: CLRBUF' sets latch a30c/a30d, which only CURT running clears, and nothing gates it with VBLANK (216339G sheet 7 a30c, a30d, a18f), so the even field wakes it 33 + 404 times, the odd field 34 + 404, the 875 scanlines of a frame (Interim 685c2bc 404 and 404, 808, none in the vertical blank)") {
  const int  evenFieldScanlines = 33 + 404;
  const int  oddFieldScanlines  = 34 + 404;
  const int  frameScanlines     = 875;
  DisplayRig rig;
  rig.runTo(FIRST_EVENFIELD_CYCLE);
  rig.wakeups.removeWakeup(Task::CURT);
  const int  evenFieldWakeups   = rig.countWakeupsToFieldEnd(Task::CURT);
  const int  oddFieldWakeups    = rig.countWakeupsToFieldEnd(Task::CURT);
  CHECK(evenFieldWakeups == evenFieldScanlines);
  CHECK(oddFieldWakeups == oddFieldScanlines);
  CHECK(evenFieldWakeups + oddFieldWakeups == frameScanlines);
}

TEST_CASE("DisplayController wakes DVT at the beginning of vertical retrace (manual 4.2; patent 4103331 col. 15), with the VBLANKPULSE of VBLANK' falling at the end of the last visible scanline (216339G sheet 7 a18c, a18d, a29a, a19d): one sync state (037: 1.19 us, 7 microcycles) after the CLRBUF that ends the field, as a56a registers DISPL.A66's VBLANK' on the HLC clock at the end of state 037 (sheet 12 a66, a56a), cycle 101807 (Interim c6241032 101808; unpatched ContrAlto 2 at the field end, 101801; Interim 685c2bc woke it at VSYNC, cycle 102137)") {
  DisplayRig rig;
  rig.runTo(FIRST_VBLANKPULSE_CYCLE - 1);
  CHECK(!rig.wakeups.hasWakeup(Task::DVT));
  rig.runTo(1);
  CHECK(rig.wakeups.hasWakeup(Task::DVT));
}

TEST_CASE("DisplayController wakes MRT 34 times in the even field and 35 in the odd from DVT's wakeup to the first visible word, the MRT of the scanline that ends the field included, as DVT runs ahead of it: MRT steps YPOS from DVT's BIAS-Y (AltoIICode3.mu, BIAS 177700 in AltoConsts23.mu) to row 0 of the cursor on the even field's first scanline (manual 4.4; 216339G sheet 7 VBLANKPULSE; Interim 685c2bc 32 and 33)") {
  const int  evenFieldWakeups = 34;
  const int  oddFieldWakeups  = 35;
  DisplayRig rig;
  rig.runTo(FIRST_FIELD_END_CYCLE - 1);
  CHECK(rig.countMRTWakeupsFromDVTToFirstWord() == evenFieldWakeups);
  CHECK(rig.countMRTWakeupsFromDVTToFirstWord() == oddFieldWakeups);
}

TEST_CASE("DisplayController wakes DVT 97888 microcycles after the even field's DVT and 98112 after the odd field's, the 437 and 438 scanlines from the start of one vertical blank to the next, as PROM DISPL.A66 blanks HLC 150 to 215 and 1024 to 1091 (216339G sheet 12 a66, a56) and VBLANKPULSE wakes DVT (sheet 7 a19d): 98000 on average, 16.66 ms (manual 4.1, appendix D; Interim 685c2bc 98000 every field, at VSYNC)") {
  const int  evenFieldCycles = 97888;
  const int  oddFieldCycles  = 98112;
  DisplayRig rig;
  rig.runTo(FIRST_VBLANKPULSE_CYCLE);
  rig.wakeups.removeWakeup(Task::DVT);
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::DVT) == evenFieldCycles);
  rig.wakeups.removeWakeup(Task::DVT);
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::DVT) == oddFieldCycles);
  rig.wakeups.removeWakeup(Task::DVT);
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::DVT) == evenFieldCycles);
}

TEST_CASE("DisplayController removes a display task's wakeup, as BLOCK does for MRT and DVT and their first instruction does for DHT and DVT") {
  DisplayRig rig;
  rig.runTo(FIRST_VBLANKPULSE_CYCLE);
  rig.controller.removeWakeup(Task::DHT);
  rig.controller.removeWakeup(Task::DVT);
  CHECK(!rig.wakeups.hasWakeup(Task::DHT));
  CHECK(!rig.wakeups.hasWakeup(Task::DVT));
}

TEST_CASE("DisplayController's CURT running clears the latch a30c/a30d that CLRBUF set, and CURT loses its wakeup at the DCARC that ends that microcycle, as the 74174 a18f registers it into WAKECURT on DCARC; the next CLRBUF wakes CURT again (216339G sheet 7 a30c, a30d, a18f) (unpatched ContrAlto 2 and Interim b177136f took the wakeup away within the microcycle)") {
  const int  firstScanlineEnd = FIRST_SCANLINE_END_CYCLE;
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.runCURT();
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
  CHECK(runUntilWakeup(rig.scheduler, rig.wakeups, Task::CURT) == firstScanlineEnd - FIRST_VISIBLE_CYCLE - 1);
}

TEST_CASE("DisplayController's CURT BLOCK sets the CURT block latch a40c/a40d, and CURT loses its wakeup at the DCARC that ends that microcycle, through the 74174 a18f (216339G sheet 7 a40c, a40d, a18f) (unpatched ContrAlto 2 and Interim b177136f took the wakeup away within the microcycle)") {
  DisplayRig rig;
  rig.runTo(FIRST_VISIBLE_CYCLE);
  rig.controller.blockCURT();
  CHECK(rig.wakeups.hasWakeup(Task::CURT));
  rig.runTo(1);
  CHECK(!rig.wakeups.hasWakeup(Task::CURT));
}

TEST_CASE("DisplayController restored from a snapshot with its Scheduler and wakeups draws on as the one saved: the field, scanline and word, the FIFO, the mode, the cursor and the display events waiting") {
  const unsigned short lowResInverse = 0140000;
  const unsigned short highRes       = 0;
  const int            x             = 40;
  const unsigned short cursor        = 0177400;
  const int            savedCycles   = FIRST_WORD_CYCLE + 3 * SCANLINE_CYCLES + 17;
  const int            laterCycles   = AltoTiming::FIELD_CYCLES;
  unsigned short       savedWord     = 1;
  DisplayRig           saved;
  DisplayRig           restored;
  saved.runServingDWT(FIRST_VISIBLE_CYCLE, &savedWord);
  saved.controller.setmode(lowResInverse);
  saved.controller.loadXPREG((unsigned short) ~x);
  saved.controller.loadCSR(cursor);
  saved.runServingDWT(savedCycles - FIRST_VISIBLE_CYCLE, &savedWord);
  saved.controller.setmode(highRes);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved.controller, restored.controller));
  unsigned short restoredWord = savedWord;
  saved.runServingDWT(laterCycles, &savedWord);
  restored.runServingDWT(laterCycles, &restoredWord);
  CHECK(restoredWord == savedWord);
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
      REQUIRE(restored.frame().word(scanline, word) == saved.frame().word(scanline, word));
    }
  }
  CHECK(restored.controller.evenfield() == saved.controller.evenfield());
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken after CURT's BLOCK holds CURT's wakeups off until the field ends, as the one saved, since the CURT block latch a40c/a40d is saved with it (216339G sheet 7 a40c, a40d, a30c, a30d)") {
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_VISIBLE_CYCLE);
  saved.acknowledgeScanlineWakeups();
  saved.controller.blockCURT();
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved.controller, restored.controller));
  CHECK(restored.countWakeupsToFieldEnd(Task::CURT) == saved.countWakeupsToFieldEnd(Task::CURT));
  CHECK(restored.countWakeupsToFieldEnd(Task::CURT) == saved.countWakeupsToFieldEnd(Task::CURT));
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken between the CLRBUF that wakes CURT and the falling edge of HSYNC wakes MRT 28 microcycles after that CLRBUF, as the one saved, since the HSYNC event waiting is saved with it (216339G sheet 12 a8b, a18g)") {
  const int  hsyncCycles   = 28;
  const int  savedCycles   = 10;
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_VERTICAL_SCANLINE_CYCLE + savedCycles);
  SnapshotCopy::copy(saved, &restored);
  CHECK(runUntilWakeup(restored.scheduler, restored.wakeups, Task::MRT) == hsyncCycles - savedCycles);
  CHECK(runUntilWakeup(saved.scheduler, saved.wakeups, Task::MRT) == hsyncCycles - savedCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken between the CLRBUF that ends the field and VBLANKPULSE wakes DVT one sync state, 7 microcycles, after that CLRBUF, as the one saved, since the VBLANKPULSE event waiting is saved with it (216339G sheet 12 a66, a56a; sheet 7 a18c, a18d)") {
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_FIELD_END_CYCLE);
  CHECK(!saved.wakeups.hasWakeup(Task::DVT));
  SnapshotCopy::copy(saved, &restored);
  CHECK(runUntilWakeup(restored.scheduler, restored.wakeups, Task::DVT) == FIRST_VBLANKPULSE_CYCLE - FIRST_FIELD_END_CYCLE);
  CHECK(runUntilWakeup(saved.scheduler, saved.wakeups, Task::DVT) == FIRST_VBLANKPULSE_CYCLE - FIRST_FIELD_END_CYCLE);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken in the field's last visible scanline before EVENFIELD flips flips it 105 microcycles before the CLRBUF that ends the field, as the one saved, since the EVENFIELD event waiting is saved with it (216339G sheet 9 a50d; sheet 12 a75)") {
  const int  savedCycles = 10;
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_EVENFIELD_CYCLE - savedCycles);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.runWhileEvenfieldIs(false) == savedCycles);
  CHECK(saved.runWhileEvenfieldIs(false) == savedCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken between the CLRBUF that ends the vertical blank and VBLANK' rising wakes DWT one sync state, 7 microcycles, after that CLRBUF, as the one saved, since the VBLANK' event waiting is saved with it (216339G sheet 7 a59b; sheet 12 a66, a56a)") {
  const int  savedCycles = 3;
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_VISIBLE_CYCLE + savedCycles);
  SnapshotCopy::copy(saved, &restored);
  CHECK(runUntilWakeup(restored.scheduler, restored.wakeups, Task::DWT) == FIRST_DWT_CYCLE - FIRST_VISIBLE_CYCLE - savedCycles);
  CHECK(runUntilWakeup(saved.scheduler, saved.wakeups, Task::DWT) == FIRST_DWT_CYCLE - FIRST_VISIBLE_CYCLE - savedCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken in a visible scanline lets DWT wake as the one saved, since VBLANK' is saved with it (216339G sheet 7 a59b)") {
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_DWT_CYCLE);
  saved.controller.blockDWT();
  SnapshotCopy::copy(saved, &restored);
  CHECK(runUntilWakeup(restored.scheduler, restored.wakeups, Task::DWT) == runUntilWakeup(saved.scheduler, saved.wakeups, Task::DWT));
  CHECK(restored.wakeups.hasWakeup(Task::DWT));
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken after the DDR_ that fills the buffer to STOPWAKE, before the microcycle's DCARC, removes DWT's wakeup at that DCARC, as the one saved, since the 74174 a18b's clock waiting is saved with it (216339G sheet 7 a18b)") {
  const int  fullWords = 12;
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_DWT_CYCLE);
  for (int word = 0; word < fullWords; word++) {
    saved.controller.loadDDR(0);
  }
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.wakeups.hasWakeup(Task::DWT));
  restored.runTo(1);
  saved.runTo(1);
  CHECK(!restored.wakeups.hasWakeup(Task::DWT));
  CHECK(!saved.wakeups.hasWakeup(Task::DWT));
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken after a DDR_, before the microcycle's DCARC, keeps the word in the RAM at that DCARC and moves it into the intermediate buffer at the next, as the one saved, since the microcycle of the last DDR_, LOADIB's clock waiting and the intermediate buffer are saved with it (216339G sheet 8 a8a, a46b, the 3404 intermediate buffer)") {
  const int            fullWords = 12;
  const unsigned short first     = 0100000;
  const unsigned short second    = 0040000;
  DisplayRig           saved;
  DisplayRig           restored;
  saved.runTo(FIRST_DWT_CYCLE);
  saved.controller.loadDDR(first);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved.controller, restored.controller));
  restored.runTo(1);
  restored.controller.loadDDR(second);
  for (int word = 2; word < fullWords; word++) {
    restored.controller.loadDDR(0);
  }
  restored.runTo(1);
  CHECK(!restored.wakeups.hasWakeup(Task::DWT));
  restored.runTo(1);
  CHECK(restored.wakeups.hasWakeup(Task::DWT));
  restored.runTo(FIRST_WORD_CYCLE - FIRST_DWT_CYCLE - 3);
  CHECK(restored.frame().word(FIRST_SCANLINE, 0) == first);
  restored.runTo(SECOND_WORD_CYCLE - FIRST_WORD_CYCLE);
  CHECK(restored.frame().word(FIRST_SCANLINE, 1) == second);
}

TEST_CASE("DisplayController restored from a snapshot taken with CURT blocked between the CLRBUF that ends the field and VBLANKPULSE wakes CURT at VBLANKPULSE, as the one saved, since the latch a30c/a30d that CLRBUF set is saved with it (216339G sheet 7 a30c, a30d, a40c, a40d, a18f)") {
  const int  savedCycles = 2;
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_VISIBLE_CYCLE);
  saved.controller.blockCURT();
  saved.runTo(FIRST_FIELD_END_CYCLE + savedCycles - FIRST_VISIBLE_CYCLE);
  SnapshotCopy::copy(saved, &restored);
  CHECK(runUntilWakeup(restored.scheduler, restored.wakeups, Task::CURT) == FIRST_VBLANKPULSE_CYCLE - FIRST_FIELD_END_CYCLE - savedCycles);
  CHECK(runUntilWakeup(saved.scheduler, saved.wakeups, Task::CURT) == FIRST_VBLANKPULSE_CYCLE - FIRST_FIELD_END_CYCLE - savedCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DisplayController restored from a snapshot taken as CURT starts running, before the microcycle's DCARC, takes CURT's wakeup away at that DCARC, as the one saved, since the 74174 a18f's clock waiting is saved with it (216339G sheet 7 a18f)") {
  DisplayRig saved;
  DisplayRig restored;
  saved.runTo(FIRST_VISIBLE_CYCLE);
  saved.controller.runCURT();
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.wakeups.hasWakeup(Task::CURT));
  restored.runTo(1);
  saved.runTo(1);
  CHECK(!restored.wakeups.hasWakeup(Task::CURT));
  CHECK(!saved.wakeups.hasWakeup(Task::CURT));
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}
