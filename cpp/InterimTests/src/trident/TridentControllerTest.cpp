#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "fakes/TridentPackFake.hpp"
#include "microcode/Task.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentController.hpp"
#include "trident/TridentGeometry.hpp"


static const unsigned short RUN_ENABLE_OFF  = 020;
static const unsigned short RUN_ENABLE_ON   = 040;
static const unsigned short SOFTWARE_BOOT   = 0100000;
static const unsigned short NOT_SELECTED    = 0010000;
static const unsigned short NOT_ON_LINE     = 0004000;
static const unsigned short NOT_READY       = 0002000;
static const unsigned short HEAD_OVERFLOW   = 0040000;
static const unsigned short DEVICE_CHECK    = 0020000;
static const unsigned short SECTOR_COUNT    = 017;
static const long long      SECTOR_NS       = 1851851;
static const long long      CYCLE_NS        = 170;
static const int            SECTOR_CYCLES   = 10894;
static const int            WORD_CYCLES     = 5;
static const unsigned short SET_DRIVE       = 077400;
static const unsigned short SET_HEAD        = 030000;
static const unsigned short SET_CYLINDER    = 050000;
static const unsigned short CONTROL         = 010000;
static const unsigned short WAIT_FOR_SECTOR = 0100000;

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

static int pulseCycle(int pulse) {
  return pulse == 0 ? 1 : (int) ((pulse * SECTOR_NS + CYCLE_NS - 1) / CYCLE_NS);
}

static void runUntil(Scheduler& scheduler, int cycle) {
  run(scheduler, cycle - (int) scheduler.cycles());
}

TEST_CASE("TridentController's STARTF with SIO bit 10 (40B) sets Run-Enable and wakes the output task once, to report status with no sector pulses (Trident memo section 4; manual appendix C)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  CHECK_FALSE(controller.isRunEnabled());
  controller.startf(RUN_ENABLE_ON);
  CHECK(controller.isRunEnabled());
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
  controller.blockOutput();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController's STARTF with SIO bit 11 (20B) resets Run-Enable and removes both Trident tasks' wakeups (Trident memo section 4; TfsBase StartIO(#20) 'turn off and reset controller')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  wakeups.assertWakeup(Task::TRIDENT_INPUT);
  controller.startf(RUN_ENABLE_OFF);
  CHECK_FALSE(controller.isRunEnabled());
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
}

TEST_CASE("TridentController decodes STARTF by its own bits, not by value: the Ethernet's 1 to 3 and the Orbit's 4 leave it alone, 44B sets Run-Enable (manual 3.3 'bits of AC0 must be 1 in order to signal devices', appendix C), not ContrAlto 2's exact values") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(017);
  CHECK_FALSE(controller.isRunEnabled());
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.startf(RUN_ENABLE_ON | 04);
  CHECK(controller.isRunEnabled());
}

TEST_CASE("TridentController's Run-Enable goes off with the reset a STARTF with BUS[0] starts, the silent boot, as ContrAlto 2's soft reset stops the controller (manual 9.2.2)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.startf(SOFTWARE_BOOT);
  CHECK_FALSE(controller.isRunEnabled());
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController's STATUS shows drive 0 with no pack Not On-Line and Not Ready, and no error (Trident memo section 4, KBLK+3 bits 4 and 5)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  CHECK(controller.status() == (NOT_ON_LINE | NOT_READY));
}

TEST_CASE("TridentController's STATUS shows drives 8 to 15 Not Selected, Not On-Line and Not Ready, as the multiplexer has 8 drives (Trident memo section 7; ContrAlto 2's 16 drives 'to make Spruce happy')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadPack(7, &pack);
  controller.selectDrive(7);
  CHECK(controller.status() == 0);
  controller.selectDrive(8);
  CHECK(controller.status() == (NOT_SELECTED | NOT_ON_LINE | NOT_READY));
  controller.selectDrive(15);
  CHECK(controller.status() == (NOT_SELECTED | NOT_ON_LINE | NOT_READY));
}

TEST_CASE("TridentController's STATUS shows the selected drive's Head Overflow and Device Check, and Not Ready while it seeks (Trident memo section 4; TfsInit 'Trident disks raise CylOvfl ... when an illegal head is selected')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadPack(0, &pack);
  controller.drive(0)->setHead(5);
  CHECK((controller.status() & ~SECTOR_COUNT) == (HEAD_OVERFLOW | DEVICE_CHECK));
  controller.drive(0)->resetDeviceCheck();
  controller.drive(0)->setHead(0);
  controller.drive(0)->setCylinder(1);
  CHECK((controller.status() & ~SECTOR_COUNT & ~HEAD_OVERFLOW) == NOT_READY);
}

TEST_CASE("TridentController counts the sectors of a turning drive 0 to 8 at every ninth of a 16.67 ms revolution, Run-Enable or not, the count STATUS shows in bits 12-15 (Trident memo sections 3, 4 and 7, the multiplexer's sector count register)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T300);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  runUntil(scheduler, pulseCycle(0));
  CHECK((controller.status() & SECTOR_COUNT) == 1);
  runUntil(scheduler, pulseCycle(1) - 1);
  CHECK((controller.status() & SECTOR_COUNT) == 1);
  scheduler.cycle();
  CHECK((controller.status() & SECTOR_COUNT) == 2);
  runUntil(scheduler, pulseCycle(8) - 1);
  CHECK((controller.status() & SECTOR_COUNT) == 8);
  scheduler.cycle();
  CHECK((controller.status() & SECTOR_COUNT) == 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController's sector pulse wakes the output task only with Run-Enable and the selected drive ready (Trident memo section 4 'woken up at every sector pulse')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.blockOutput();
  runUntil(scheduler, pulseCycle(0));
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.blockOutput();
  controller.drive(0)->setCylinder(800);
  runUntil(scheduler, pulseCycle(1));
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  CHECK((controller.status() & SECTOR_COUNT) == 2);
}

TEST_CASE("TridentController gives no sector pulse without a drive turning: an empty drive 0 neither counts sectors nor wakes the output task (Trident memo section 4)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.blockOutput();
  run(scheduler, 3 * SECTOR_CYCLES);
  CHECK((controller.status() & SECTOR_COUNT) == 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController's output task BLOCK removes only the output task's wakeup, and the input task's BLOCK only its own (manual 2.4)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  wakeups.assertWakeup(Task::TRIDENT_INPUT);
  controller.blockOutput();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  CHECK(wakeups.hasWakeup(Task::TRIDENT_INPUT));
  controller.blockInput();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
}

TEST_CASE("TridentController wakes the output task while its output FIFO holds 12 words or fewer, at least 4 free, and not with 13 (TriConBody.mu 'Wakeup control'; Trident memo section 7)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadTag(0);
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  for (int words = 2; words <= 12; words++) {
    controller.loadData(0);
  }
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.loadData(13);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController takes a word from its output FIFO every 826 ns, the 2240th of a sector ContrAlto 2 makes up for the command state (P4), and a Set Drive tag selects the drive in its low 4 bits (TriConBody.mu NEWDR 'T_ 77400')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadTag(SET_DRIVE | 8);
  controller.loadTag(SET_DRIVE | 0);
  run(scheduler, WORD_CYCLES - 1);
  CHECK((controller.status() & NOT_SELECTED) == 0);
  scheduler.cycle();
  CHECK((controller.status() & NOT_SELECTED) == NOT_SELECTED);
  run(scheduler, WORD_CYCLES - 1);
  CHECK((controller.status() & NOT_SELECTED) == NOT_SELECTED);
  scheduler.cycle();
  CHECK((controller.status() & NOT_SELECTED) == 0);
}

TEST_CASE("TridentController's Set Head tag selects the head in its low 5 bits, Head Overflow past the pack's heads (TriConBody.mu 'T_ 30000; L_ SHREG OR T'; TfsInit)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.loadTag(SET_HEAD | 4);
  run(scheduler, WORD_CYCLES);
  CHECK(controller.drive(0)->head() == 4);
  controller.loadTag(SET_HEAD | 5);
  run(scheduler, WORD_CYCLES);
  CHECK(controller.drive(0)->hasHeadOverflow());
}

TEST_CASE("TridentController's Set Cylinder tag seeks the cylinder in its low 10 bits (TriConBody.mu SENDTRK 'L_ 40000 OR T' after 'T_ 10000 OR T')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.loadTag(SET_CYLINDER | 814);
  run(scheduler, WORD_CYCLES);
  CHECK(controller.drive(0)->isNotReady());
  run(scheduler, (int) (TridentDrive::seekNanoseconds(814) / CYCLE_NS) + 1);
  CHECK(controller.drive(0)->cylinder() == 814);
}

TEST_CASE("TridentController's Control tag gives the drive Head Advance (1), Rezero (2), Head Select (4), Device Check Reset (10B) and Reset Head Register (20B), as the T-300 Theory of Operations 3-13 via ContrAlto 2 (TriConBody.mu SECOK 'L_ 10014 ... ENABLE HEAD AND RESET DISK ERR'S')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.loadTag(SET_HEAD | 2);
  controller.loadTag(CONTROL | 1);
  run(scheduler, 2 * WORD_CYCLES);
  CHECK(controller.drive(0)->head() == 3);
  controller.loadTag(CONTROL | 020);
  run(scheduler, WORD_CYCLES);
  CHECK(controller.drive(0)->head() == 0);
  controller.loadTag(SET_HEAD | 7);
  controller.loadTag(CONTROL | 014);
  run(scheduler, 2 * WORD_CYCLES);
  CHECK_FALSE(controller.drive(0)->hasDeviceCheck());
  controller.loadTag(SET_CYLINDER | 1);
  controller.loadTag(CONTROL | 2);
  run(scheduler, 2 * WORD_CYCLES);
  CHECK(controller.drive(0)->isNotReady());
  CHECK(controller.drive(0)->head() == 0);
}

TEST_CASE("TridentController's Control tag Head Select raises Device Check with no pack, and a tag without its enable bit 10000B leaves the drive alone (TriConBody.mu NO-R/W 'the control tag line must be removed while leaving the rezero bit on')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadTag(2);
  controller.loadTag(SET_HEAD & ~CONTROL);
  controller.loadTag(CONTROL | 4);
  run(scheduler, 2 * WORD_CYCLES);
  CHECK_FALSE(controller.drive(0)->hasDeviceCheck());
  run(scheduler, WORD_CYCLES);
  CHECK(controller.drive(0)->hasDeviceCheck());
}

TEST_CASE("TridentController takes a data word from its output FIFO in the command state and ignores it ('CONTROLLER WILL IGNORE UNEXPECTED DATA WORDS', TriConBody.mu), and drives 8 to 15 take only Set Drive") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadData(SET_DRIVE | 8);
  controller.loadTag(SET_DRIVE | 9);
  controller.loadTag(SET_HEAD | 1);
  controller.loadTag(CONTROL | 037);
  controller.loadTag(SET_CYLINDER | 1);
  run(scheduler, 2 * WORD_CYCLES - 1);
  CHECK((controller.status() & NOT_SELECTED) == 0);
  run(scheduler, 3 * WORD_CYCLES + 2);
  CHECK((controller.status() & NOT_SELECTED) == NOT_SELECTED);
  CHECK(controller.status() == (NOT_SELECTED | NOT_ON_LINE | NOT_READY));
}

TEST_CASE("TridentController holds its output FIFO after a tag with bit 0 until the next sector pulse (TriConBody.mu SECOK 'KTAG_ 100000 ... forces the controller to wait until the next sector pulse')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  runUntil(scheduler, pulseCycle(0));
  controller.loadTag(WAIT_FOR_SECTOR);
  controller.loadTag(SET_HEAD | 3);
  run(scheduler, 3 * WORD_CYCLES);
  CHECK(controller.drive(0)->head() == 0);
  runUntil(scheduler, pulseCycle(1) + WORD_CYCLES - 1);
  CHECK(controller.drive(0)->head() == 0);
  scheduler.cycle();
  CHECK(controller.drive(0)->head() == 3);
}

TEST_CASE("TridentController's WAIT turns the output task's wakeup off till the next sector pulse: KTAG<- and KDTA<- leave it off, as the microcode waits for the sector after selecting a drive or a cylinder (TriConBody.mu NEWDR, SENDTRK, CK-CNT 'TURN OFF WAKE UP TILL SECTOR'; P2, not ContrAlto 2)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  runUntil(scheduler, pulseCycle(0));
  controller.startf(RUN_ENABLE_ON);
  controller.waitForSector();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.loadTag(SET_DRIVE | 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  run(scheduler, WORD_CYCLES);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  runUntil(scheduler, pulseCycle(1) - 1);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.loadData(0);
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController's STARTF with SIO bit 10 (40B) wakes the output task after a WAIT too, as it wakes the microcode once with no sector pulse (Trident memo section 4)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.waitForSector();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(SET_DRIVE | 0);
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController's EMPTY turns the output task's wakeup off until the output FIFO empties, and leaves it with the FIFO empty (TriConBody.mu DCB+1L, SEMPTY 'Wait til write FIFO empty')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.loadTag(SET_DRIVE | 0);
  controller.loadTag(SET_DRIVE | 0);
  controller.waitForEmpty();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.loadTag(SET_DRIVE | 0);
  run(scheduler, 3 * WORD_CYCLES - 1);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.waitForEmpty();
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController's RESET clears the selected drive's errors ('RESET INPUT FIFO & CLR ERRORS', TriConBody.mu)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(TridentGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.drive(0)->setHead(5);
  controller.resetInputAndErrors();
  CHECK((controller.status() & (HEAD_OVERFLOW | DEVICE_CHECK)) == 0);
}
