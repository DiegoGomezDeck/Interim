#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/TridentPackFake.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotEntries.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/AltoTiming.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentController.hpp"
#include "words/Word16.hpp"


static const unsigned short RUN_ENABLE_OFF   = 020;
static const unsigned short RUN_ENABLE_ON    = 040;
static const unsigned short SOFTWARE_BOOT    = 0100000;
static const unsigned short NOT_SELECTED     = 0010000;
static const unsigned short NOT_ON_LINE      = 0004000;
static const unsigned short NOT_READY        = 0002000;
static const unsigned short HEAD_OVERFLOW    = 0040000;
static const unsigned short DEVICE_CHECK     = 0020000;
static const unsigned short SECTOR_COUNT     = 017;
static const long long      SECTOR_NS        = 1851851;
static const long long      CYCLE_NS         = 170;
static const int            SECTOR_CYCLES    = 10894;
static const unsigned short SET_DRIVE        = 077400;
static const unsigned short SET_HEAD         = 030000;
static const unsigned short SET_CYLINDER     = 050000;
static const unsigned short CONTROL          = 010000;
static const unsigned short WAIT_FOR_SECTOR  = 0100000;
static const unsigned short READ             = 0100;
static const int            WORD_CYCLES      = 10;
static const long long      WORD_NS          = 1653;
static const unsigned short INPUT_LATE       = 0000200;
static const unsigned short COMPARE_ERROR    = 0000100;
static const unsigned short OUTPUT_LATE      = 0000400;
static const unsigned short SECTOR_OVERFLOW  = 0001000;
static const unsigned short READ_ONLY        = 0000040;
static const unsigned short WRITE            = 0200;
static const unsigned short START_BIT        = 1;
static const int            LATE_WORDS       = 8;

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

static int pulseCycle(int pulse) {
  return pulse == 0 ? 1 : (int) ((pulse * AltoTiming::schedulerNanoseconds(SECTOR_NS) + CYCLE_NS - 1) / CYCLE_NS);
}

static void runUntil(Scheduler& scheduler, int cycle) {
  run(scheduler, cycle - (int) scheduler.cycles());
}

static int wordCycle(int words) {
  return (int) ((words * AltoTiming::schedulerNanoseconds(WORD_NS) + CYCLE_NS - 1) / CYCLE_NS);
}

static int larger(int words, int otherWords) {
  return words > otherWords ? words : otherWords;
}

static int firstGapWords() {
  return larger(TridentController::FIRST_READ_GAP_WORDS, TridentController::FIRST_WRITE_GAP_WORDS);
}

static int nextGapWords() {
  return larger(TridentController::NEXT_READ_GAP_WORDS, TridentController::NEXT_WRITE_GAP_WORDS);
}

static int blockWords(int gapWords, int words) {
  return 1 + gapWords + 1 + 1 + words + TridentController::ECC_WORDS;
}

static int readWordCycle(int word) {
  return wordCycle(1 + firstGapWords() + 1 + 1 + word);
}

static int labelWordCycle(int word) {
  return wordCycle(blockWords(firstGapWords(), 2) + 1 + nextGapWords() + 1 + 1 + word);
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
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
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
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadPack(0, &pack);
  controller.drive(0)->setHead(5);
  CHECK((controller.status() & ~SECTOR_COUNT) == (HEAD_OVERFLOW | DEVICE_CHECK));
  controller.drive(0)->resetDeviceCheck();
  controller.drive(0)->setHead(0);
  controller.drive(0)->setCylinder(1);
  CHECK((controller.status() & ~SECTOR_COUNT & ~HEAD_OVERFLOW) == NOT_READY);
}

TEST_CASE("TridentController counts the sectors of a turning drive 0 to 8 at every ninth of a 16.67 ms revolution, timed by the drive's own clock against microcycles of 170.068 ns (216339G sheet 14), Run-Enable or not, the count STATUS shows in bits 12-15 (Trident memo sections 3, 4 and 7, the multiplexer's sector count register)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T300);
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
  TridentPackFake   pack(PackGeometry::T80);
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
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(0);
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  for (int words = 2; words <= 12; words++) {
    controller.loadData(0);
  }
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.loadData(13);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentController takes a word from its output FIFO every 1653 ns in the command state, at most one a word tick of 16 bit clocks, not ContrAlto 2's made-up 826 ns (TriCon schematic sheet 8, -READ'OUTR H10 49B on the bit counter's TC; P4), and a Set Drive tag selects the drive in its low 4 bits (TriConBody.mu NEWDR 'T_ 77400')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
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

TEST_CASE("TridentController takes a word from its output FIFO every 1653 ns on average, its word clock keeping the time each word loses to the 170 ns cycle: the 10th tag is carried out 98 cycles after the first is loaded, not 100") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  for (int tag = 1; tag < 10; tag++) {
    controller.loadTag(SET_DRIVE | 0);
  }
  controller.loadTag(SET_DRIVE | 8);
  runUntil(scheduler, 97);
  CHECK((controller.status() & NOT_SELECTED) == 0);
  scheduler.cycle();
  CHECK((controller.status() & NOT_SELECTED) == NOT_SELECTED);
}

TEST_CASE("TridentController's Set Head tag selects the head in its low 5 bits, Head Overflow past the pack's heads (TriConBody.mu 'T_ 30000; L_ SHREG OR T'; TfsInit)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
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
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(SET_CYLINDER | 814);
  run(scheduler, WORD_CYCLES);
  CHECK(controller.drive(0)->isNotReady());
  run(scheduler, (int) (AltoTiming::schedulerNanoseconds(TridentDrive::seekNanoseconds(814)) / CYCLE_NS) + 1);
  CHECK(controller.drive(0)->cylinder() == 814);
}

TEST_CASE("TridentController's Control tag gives the drive Head Advance (1), Rezero (2), Head Select (4), Device Check Reset (10B) and Reset Head Register (20B), as the T-300 Theory of Operations 3-13 via ContrAlto 2 (TriConBody.mu SECOK 'L_ 10014 ... ENABLE HEAD AND RESET DISK ERR'S')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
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
  controller.startf(RUN_ENABLE_ON);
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
  controller.startf(RUN_ENABLE_ON);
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
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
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
  TridentPackFake   pack(PackGeometry::T80);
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
  controller.startf(RUN_ENABLE_ON);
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
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.drive(0)->setHead(5);
  controller.resetInputAndErrors();
  CHECK((controller.status() & (HEAD_OVERFLOW | DEVICE_CHECK)) == 0);
}

static TridentPackFake* headerOnSector1(TridentPackFake* pack) {
  pack->write(0, 0, 1, DiskRecord::HEADER, 0, 0123);
  pack->write(0, 0, 1, DiskRecord::HEADER, 1, 0456);
  return pack;
}

TEST_CASE("TridentController's Read, the Control tag's 100B, reads a word of the sector's header every 1653 ns, a 1120th of the sector, as many as the data word after the tag less one, then 4 zero words for the checksum and ECC, into its input FIFO (TriConBody.mu 'KDTA_ LAST1 SEND WORD COUNT+1', R-EXIT2 'READ IN 2 EXTRA WORDS'; Trident memo section 7; P13)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  runUntil(scheduler, readWordCycle(1) - 1);
  CHECK(controller.inputCount() == 0);
  scheduler.cycle();
  CHECK(controller.inputCount() == 1);
  run(scheduler, 6 * WORD_CYCLES);
  CHECK(controller.inputCount() == 6);
  CHECK(controller.takeInput() == 0123);
  CHECK(controller.takeInput() == 0456);
  for (int word = 0; word < 4; word++) {
    CHECK(controller.takeInput() == 0);
  }
}

static void checkReadAt(Scheduler& scheduler, TridentController& controller, int words, int tick) {
  runUntil(scheduler, wordCycle(tick) - 1);
  CHECK(controller.inputCount() == words - 1);
  scheduler.cycle();
  CHECK(controller.inputCount() == words);
}

TEST_CASE("TridentController's Read of a sector's first block holds its output FIFO for the gap after the Control tag, then takes the count, and reads the first word the tick after the start bit the Write recorded at the end of its own gap, the larger of the two (TriCon schematic sheet 9: PROM 54A addressed by READ; sheet 8: 60A holds the bit counter until the recorded start bit reaches -ID[14])") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  checkReadAt(scheduler, controller, 1, 1 + firstGapWords() + 1 + 1 + 1);
}

TEST_CASE("TridentController's Read of a later block takes its Control tag the tick after the 4 ECC words of the block before, and reads its first word after the later blocks' gap, the start bit and the count (TriCon schematic sheets 8 and 9; Trident memo section 5)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  controller.loadTag(CONTROL | READ);
  controller.loadData(11);
  checkReadAt(scheduler, controller, 2 + TridentController::ECC_WORDS + 1, blockWords(firstGapWords(), 2) + 1 + nextGapWords() + 1 + 1 + 1);
}

TEST_CASE("TridentController reads a word every 1653 ns on average, its word clock keeping the time each word loses to the 170 ns cycle, as the sector pulse does: the 6th word of a header Read comes 5 word times of 1653 ns after the first, not 50 cycles (Trident memo figure 1 '16 bit word every 1.65 us')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  runUntil(scheduler, readWordCycle(6) - 1);
  CHECK(controller.inputCount() == 5);
  scheduler.cycle();
  CHECK(controller.inputCount() == 6);
}

TEST_CASE("TridentController wakes the input task while its input FIFO holds 4 words or more (TriConBody.mu 'Wakeup control'; Trident memo section 7)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  runUntil(scheduler, readWordCycle(4) - 1);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
  scheduler.cycle();
  CHECK(wakeups.hasWakeup(Task::TRIDENT_INPUT));
  controller.takeInput();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
}

TEST_CASE("TridentController reads the header, the label and then the data of a sector, a Read each, and the sector pulse starts the next sector at its header; output words wait while it reads (Trident memo section 3)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  pack.write(0, 0, 1, DiskRecord::HEADER, 0, 0111);
  pack.write(0, 0, 1, DiskRecord::LABEL,  0, 0222);
  pack.write(0, 0, 1, DiskRecord::DATA,   0, 0333);
  pack.write(0, 0, 2, DiskRecord::HEADER, 0, 0444);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  for (int record = 0; record < 3; record++) {
    controller.loadTag(CONTROL | READ);
    controller.loadData(2);
  }
  runUntil(scheduler, wordCycle(blockWords(firstGapWords(), 1) + 2 * blockWords(nextGapWords(), 1)));
  CHECK(controller.inputCount() == 15);
  CHECK(controller.takeInput() == 0111);
  for (int word = 1; word < 5; word++) {
    controller.takeInput();
  }
  CHECK(controller.takeInput() == 0222);
  for (int word = 1; word < 5; word++) {
    controller.takeInput();
  }
  CHECK(controller.takeInput() == 0333);
  for (int word = 1; word < 5; word++) {
    controller.takeInput();
  }
  runUntil(scheduler, pulseCycle(1));
  controller.loadTag(CONTROL | READ);
  controller.loadData(2);
  run(scheduler, blockWords(firstGapWords(), 1) * WORD_CYCLES);
  CHECK(controller.takeInput() == 0444);
}

TEST_CASE("TridentController compares the words it reads with the data words after the count, the first two always and then until a zero word, and a difference raises Compare Error (TriConBody.mu CHECK 'the first two words of a block are always checked, followed by additional words until a zero word'; Trident memo section 4 bit 9)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  controller.loadData(0123);
  controller.loadData(0456);
  run(scheduler, blockWords(firstGapWords(), 2) * WORD_CYCLES);
  CHECK((controller.status() & COMPARE_ERROR) == 0);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  controller.loadData(0);
  controller.loadData(0457);
  run(scheduler, blockWords(nextGapWords(), 2) * WORD_CYCLES);
  CHECK((controller.status() & COMPARE_ERROR) == COMPARE_ERROR);
  CHECK(controller.inputCount() == 12);
}

TEST_CASE("TridentController raises Input Late when a word comes with its input FIFO full of 16, and loses the word (Trident memo section 4 bit 8; TriConBody.mu)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  controller.loadTag(CONTROL | READ);
  controller.loadData(11);
  while (controller.inputCount() < 16) {
    scheduler.cycle();
  }
  CHECK((controller.status() & INPUT_LATE) == 0);
  run(scheduler, WORD_CYCLES + 1);
  CHECK(controller.inputCount() == 16);
  CHECK((controller.status() & INPUT_LATE) == INPUT_LATE);
  CHECK(controller.takeInput() == 0123);
}

TEST_CASE("TridentController's Read raises Device Check and reads nothing while the drive is not ready, as ContrAlto 2 does") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(SET_CYLINDER | 100);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  run(scheduler, 2 * WORD_CYCLES + 7 * WORD_CYCLES);
  CHECK(controller.inputCount() == 0);
  CHECK(controller.drive(0)->hasDeviceCheck());
}

TEST_CASE("TridentController's RESET empties the input FIFO, taking the input task's wakeup away, and clears Input Late and Compare Error ('RESET INPUT FIFO & CLR ERRORS', TriConBody.mu NO-R/W 'RESET defines the input FIFO as empty')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  controller.loadData(0124);
  controller.loadTag(CONTROL | READ);
  controller.loadData(11);
  runUntil(scheduler, labelWordCycle(12));
  CHECK((controller.status() & (INPUT_LATE | COMPARE_ERROR)) == (INPUT_LATE | COMPARE_ERROR));
  controller.resetInputAndErrors();
  CHECK(controller.inputCount() == 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
  CHECK((controller.status() & (INPUT_LATE | COMPARE_ERROR)) == 0);
}

TEST_CASE("TridentController gives 0 for a word taken from an empty input FIFO, as ContrAlto 2 does") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller(&scheduler, &wakeups);
  controller.reset();
  CHECK(controller.takeInput() == 0);
  CHECK(controller.inputCount() == 0);
}

TEST_CASE("TridentController's Write, the Control tag's 200B, takes the count+1 after the tag and skips the words before the start bit 1, a word every 1653 ns, then writes count words into the sector's record a word every 1653 ns, as the disk takes them; then tags work again (TriConBody.mu WRITE 'KDTA_ ONE ... SEND START BIT TO DISK'; Trident memo section 7 'the high data transfer rates of the Trident disk (1.65 us per word)')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(3);
  controller.loadData(0);
  controller.loadData(START_BIT);
  controller.loadData(0123);
  controller.loadData(0456);
  controller.loadTag(SET_HEAD | 3);
  const int gap = TridentController::FIRST_WRITE_GAP_WORDS;
  runUntil(scheduler, wordCycle(gap + 5) - 1);
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 0) == 0);
  scheduler.cycle();
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 0) == 0123);
  runUntil(scheduler, wordCycle(gap + 6) - 1);
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 1) == 0);
  scheduler.cycle();
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 1) == 0456);
  run(scheduler, (TridentController::ECC_WORDS + 1) * WORD_CYCLES);
  CHECK(controller.drive(0)->head() == 3);
  CHECK(controller.status() == 1);
}

static void loadWrite(TridentController& controller, int words, unsigned short first) {
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(Word16::fromInt(words + 1));
  controller.loadData(START_BIT);
  for (int word = 0; word < words; word++) {
    controller.loadData(Word16::fromInt(first + word));
  }
}

static void checkWrittenAt(Scheduler& scheduler, TridentPackFake& pack, DiskRecord record, unsigned short word, int tick) {
  runUntil(scheduler, wordCycle(tick) - 1);
  CHECK(pack.read(0, 0, 1, record, 0) == 0);
  scheduler.cycle();
  CHECK(pack.read(0, 0, 1, record, 0) == word);
}

TEST_CASE("TridentController's Write of a sector's first block holds the words after the Control tag in its output FIFO for the gap the timing PROM gives the first block, then takes the count, then the start bit, and writes the first data word the tick after (TriCon schematic sheet 9: word counter 29A-32A reset by -TAG'EN, comparator 43A against PROM 54A addressed by WRITE and latch 55C, CONT'EN 72B; Trident memo section 5 'words lost for the 1st block')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  loadWrite(controller, 2, 0123);
  checkWrittenAt(scheduler, pack, DiskRecord::HEADER, 0123, 1 + TridentController::FIRST_WRITE_GAP_WORDS + 1 + 1 + 1);
}

TEST_CASE("TridentController's Write of a later block takes its Control tag the tick after the ECC words of the block before, and holds the words after it for the gap the timing PROM gives the later blocks (TriCon schematic sheet 9: ECC'SH, then CONT'EN takes the next tag; Trident memo section 5 'words lost for successive blocks')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  loadWrite(controller, 2, 0123);
  loadWrite(controller, 1, 0456);
  const int lastHeaderWord = 1 + TridentController::FIRST_WRITE_GAP_WORDS + 1 + 1 + 2;
  const int labelTag       = lastHeaderWord + TridentController::ECC_WORDS + 1;
  checkWrittenAt(scheduler, pack, DiskRecord::LABEL, 0456, labelTag + TridentController::NEXT_WRITE_GAP_WORDS + 1 + 1 + 1);
}

TEST_CASE("TridentController raises Output Late when its output FIFO is empty at a word it must write, and ends the write (Trident memo section 4 bit 7; TriConBody.mu WABORT 'write data-late')") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(3);
  controller.loadData(START_BIT);
  controller.loadData(0123);
  runUntil(scheduler, wordCycle(TridentController::FIRST_WRITE_GAP_WORDS + 5) - 1);
  CHECK((controller.status() & OUTPUT_LATE) == 0);
  scheduler.cycle();
  CHECK((controller.status() & OUTPUT_LATE) == OUTPUT_LATE);
  controller.loadData(0456);
  run(scheduler, 2 * WORD_CYCLES);
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 0) == 0123);
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 1) == 0);
}

TEST_CASE("TridentController raises Sector Overflow when the sector pulse comes during a write (Trident memo sections 4 bit 6 and 5; ContrAlto 2's STATUS comment)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(3);
  runUntil(scheduler, pulseCycle(1) - 1);
  CHECK((controller.status() & SECTOR_OVERFLOW) == 0);
  scheduler.cycle();
  CHECK((controller.status() & SECTOR_OVERFLOW) == SECTOR_OVERFLOW);
}

static void loadLateRead(TridentController& controller, Scheduler& scheduler, int words) {
  controller.loadTag(CONTROL | READ);
  controller.loadData(2);
  controller.loadTag(CONTROL | READ);
  controller.loadData(2);
  runUntil(scheduler, pulseCycle(1) - wordCycle(1 + nextGapWords() + 1 + 1 + LATE_WORDS));
  while (controller.inputCount() > 0) {
    controller.takeInput();
  }
  controller.loadTag(CONTROL | READ);
  controller.loadData(Word16::fromInt(words + 1));
}

static TridentPackFake* dataOnSector1AndHeaderOnSector2(TridentPackFake* pack, int words) {
  for (int word = 0; word < words; word++) {
    pack->write(0, 0, 1, DiskRecord::DATA, word, 0333);
    pack->write(0, 0, 2, DiskRecord::HEADER, word, 0777);
  }
  return pack;
}

TEST_CASE("TridentController's Write that the sector pulse overtakes goes on, with Sector Overflow, and writes no word into the next sector's records: its words fall in the gap before the next header (TriCon schematic sheet 9: SECTOR sets SEC'OVFL, 55A, and clears latch 55C, but does not reset the word counter 29A-32A)") {
  const int         words = 40;
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  loadWrite(controller, 1, 0111);
  loadWrite(controller, 1, 0222);
  runUntil(scheduler, pulseCycle(1) - wordCycle(1 + TridentController::NEXT_WRITE_GAP_WORDS + 1 + 1 + LATE_WORDS));
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(words + 1);
  controller.loadData(START_BIT);
  for (int word = 0; word < words; word++) {
    controller.loadData(0333);
    run(scheduler, WORD_CYCLES);
  }
  run(scheduler, 2 * 16 * WORD_CYCLES);
  CHECK(pack.read(0, 0, 1, DiskRecord::DATA, 0) == 0333);
  CHECK(pack.read(0, 0, 1, DiskRecord::DATA, words - 1) == 0);
  for (int word = 0; word < words; word++) {
    CHECK(pack.read(0, 0, 2, DiskRecord::HEADER, word) == 0);
  }
  CHECK((controller.status() & (SECTOR_OVERFLOW | OUTPUT_LATE)) == SECTOR_OVERFLOW);
}

TEST_CASE("TridentController's Read that the sector pulse overtakes goes on for its count and reads the zeros of the gap before the next header, no word of the next sector's records (TriCon schematic sheet 9: SECTOR does not reset the word counter 29A-32A)") {
  const int         words = 40;
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, dataOnSector1AndHeaderOnSector2(&pack, words));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  loadLateRead(controller, scheduler, words);
  int  wordsRead  = 0;
  int  dataWords  = 0;
  bool readHeader = false;
  for (int tick = 0; tick < 2 * words; tick++) {
    run(scheduler, WORD_CYCLES);
    while (controller.inputCount() > 0) {
      const unsigned short word = controller.takeInput();
      wordsRead++;
      dataWords  += word == 0333 ? 1 : 0;
      readHeader  = readHeader || word == 0777;
    }
  }
  CHECK(wordsRead == words + TridentController::ECC_WORDS);
  CHECK(dataWords > 0);
  CHECK(dataWords <= LATE_WORDS);
  CHECK_FALSE(readHeader);
}

TEST_CASE("TridentController's Read after the one the sector pulse overtook reads the header of the sector the pulse started, as that is the next block under the head (TriCon schematic sheet 8: 60A frames a Read with the start bit recorded on the disk)") {
  const int         words = LATE_WORDS + 2;
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, dataOnSector1AndHeaderOnSector2(&pack, words));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  loadLateRead(controller, scheduler, words);
  runUntil(scheduler, pulseCycle(1) + 8 * WORD_CYCLES);
  while (controller.inputCount() > 0) {
    controller.takeInput();
  }
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  run(scheduler, blockWords(firstGapWords(), 2) * WORD_CYCLES);
  CHECK(controller.inputCount() == 2 + TridentController::ECC_WORDS);
  CHECK(controller.takeInput() == 0777);
  CHECK(controller.takeInput() == 0777);
}

TEST_CASE("TridentController's fourth Write in one sector writes nothing into the pack, and the next sector's header stays as it was, as the pack has only a header, a label and a data record a sector (Trident memo section 3)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  loadWrite(controller, 1, 0111);
  loadWrite(controller, 1, 0222);
  loadWrite(controller, 1, 0333);
  run(scheduler, wordCycle(blockWords(TridentController::FIRST_WRITE_GAP_WORDS, 1) + 2 * blockWords(TridentController::NEXT_WRITE_GAP_WORDS, 1)));
  loadWrite(controller, 1, 0777);
  run(scheduler, wordCycle(2 * blockWords(TridentController::NEXT_WRITE_GAP_WORDS, 1)));
  CHECK(pack.read(0, 0, 1, DiskRecord::DATA, 0) == 0333);
  CHECK(pack.read(0, 0, 2, DiskRecord::HEADER, 0) == 0);
}

TEST_CASE("TridentController's fourth Read in one sector reads no word of the pack, only its 4 zero words for the checksum and ECC, not the next sector's header") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  pack.write(0, 0, 2, DiskRecord::HEADER, 0, 0444);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  for (int record = 0; record < 3; record++) {
    controller.loadTag(CONTROL | READ);
    controller.loadData(2);
  }
  runUntil(scheduler, wordCycle(blockWords(firstGapWords(), 1) + 2 * blockWords(nextGapWords(), 1)));
  while (controller.inputCount() > 0) {
    controller.takeInput();
  }
  controller.loadTag(CONTROL | READ);
  controller.loadData(2);
  run(scheduler, 2 * blockWords(nextGapWords(), 1) * WORD_CYCLES);
  const int eccWords = TridentController::ECC_WORDS;
  CHECK(controller.inputCount() == eccWords);
  for (int word = 0; word < eccWords; word++) {
    CHECK(controller.takeInput() == 0);
  }
}

TEST_CASE("TridentController's Read whose count is larger than its record stops at the record's size: a header Read of 11 words reads the header's 2 words and then the 4 zero words, nothing past the header") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(12);
  run(scheduler, blockWords(firstGapWords(), 11) * WORD_CYCLES);
  CHECK(controller.inputCount() == 2 + TridentController::ECC_WORDS);
  CHECK(controller.takeInput() == 0123);
  CHECK(controller.takeInput() == 0456);
}

TEST_CASE("TridentController's Write whose count is larger than its record stops at the record's size: a header Write of 3 words writes the header's 2 words and nothing past the header") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  loadWrite(controller, 3, 0123);
  run(scheduler, wordCycle(2 * blockWords(TridentController::FIRST_WRITE_GAP_WORDS, 3)));
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 0) == 0123);
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 1) == 0124);
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 2) == 0);
}

TEST_CASE("TridentController's Write raises Device Check and writes nothing while the drive is not ready, as ContrAlto 2 does") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(SET_CYLINDER | 100);
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(2);
  controller.loadData(START_BIT);
  controller.loadData(0123);
  run(scheduler, 6 * WORD_CYCLES);
  CHECK(controller.drive(0)->hasDeviceCheck());
  CHECK(pack.read(0, 0, 1, DiskRecord::HEADER, 0) == 0);
  CHECK(pack.read(100, 0, 1, DiskRecord::HEADER, 0) == 0);
}

TEST_CASE("TridentController's RESET clears Output Late and Sector Overflow ('RESET INPUT FIFO & CLR ERRORS', TriConBody.mu)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(3);
  runUntil(scheduler, pulseCycle(1));
  controller.loadData(START_BIT);
  run(scheduler, 2 * WORD_CYCLES);
  CHECK((controller.status() & (OUTPUT_LATE | SECTOR_OVERFLOW)) == (OUTPUT_LATE | SECTOR_OVERFLOW));
  controller.resetInputAndErrors();
  CHECK((controller.status() & (OUTPUT_LATE | SECTOR_OVERFLOW)) == 0);
}

TEST_CASE("TridentController holds Output Late and Sector Overflow cleared and its output FIFO empty while Run-Enable is off: STARTF 20B clears them and drops the words waiting, and a tag loaded then is lost (TriCon schematic sheet 7 -CLR'ERR = NOR(not RUN'EN, RESET); sheet 10 output FIFO pointers 14A and 27A MR' = RUN'EN; P5)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | WRITE);
  controller.loadData(3);
  runUntil(scheduler, pulseCycle(1));
  controller.loadData(START_BIT);
  run(scheduler, 2 * WORD_CYCLES);
  controller.loadTag(SET_DRIVE | 8);
  controller.startf(RUN_ENABLE_OFF);
  CHECK((controller.status() & (OUTPUT_LATE | SECTOR_OVERFLOW)) == 0);
  controller.loadTag(SET_DRIVE | 9);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  run(scheduler, 3 * WORD_CYCLES);
  CHECK((controller.status() & NOT_SELECTED) == 0);
}

TEST_CASE("TridentController holds Input Late and Compare Error cleared and its input FIFO empty while Run-Enable is off: STARTF 20B clears them, empties the input FIFO and stops the Read (TriCon schematic sheet 7 -CLR'ERR; sheet 12 input FIFO pointers 37A and 59A MR' = CLR'ERR; sheet 16 tag registers 52A and 53A cleared by RUN'EN low; P5)") {
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  controller.loadPack(0, headerOnSector1(&pack));
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  controller.loadData(0124);
  controller.loadTag(CONTROL | READ);
  controller.loadData(11);
  runUntil(scheduler, labelWordCycle(12));
  CHECK((controller.status() & (INPUT_LATE | COMPARE_ERROR)) == (INPUT_LATE | COMPARE_ERROR));
  controller.startf(RUN_ENABLE_OFF);
  CHECK(controller.inputCount() == 0);
  CHECK((controller.status() & (INPUT_LATE | COMPARE_ERROR)) == 0);
  run(scheduler, 4 * WORD_CYCLES);
  CHECK(controller.inputCount() == 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
}

static const int RECORD_WORDS[3] = { 2, 10, 1024 };

static unsigned short sectorWord(int record, int word) {
  return Word16::fromInt(record * 02000 + word + 1);
}

static void waitForOutputWakeup(Scheduler& scheduler, const PriorityEncoder& wakeups) {
  while (!wakeups.hasWakeup(Task::TRIDENT_OUTPUT)) {
    scheduler.cycle();
  }
}

static void writeSector(Scheduler& scheduler, const PriorityEncoder& wakeups, TridentController& controller) {
  for (int record = 0; record < 3; record++) {
    controller.loadTag(CONTROL | WRITE);
    controller.loadData(Word16::fromInt(RECORD_WORDS[record] + 1));
    controller.loadData(START_BIT);
    for (int word = 0; word < RECORD_WORDS[record]; word++) {
      waitForOutputWakeup(scheduler, wakeups);
      controller.loadData(sectorWord(record, word));
    }
  }
}

static int readSector(Scheduler& scheduler, TridentController& controller, unsigned short* words, int count) {
  for (int record = 0; record < 3; record++) {
    controller.loadTag(CONTROL | READ);
    controller.loadData(Word16::fromInt(RECORD_WORDS[record] + 1));
  }
  int taken = 0;
  for (int cycle = 0; cycle < SECTOR_CYCLES && taken < count; cycle++) {
    scheduler.cycle();
    while (controller.inputCount() > 0 && taken < count) {
      words[taken] = controller.takeInput();
      taken++;
    }
  }
  return taken;
}

TEST_CASE("TridentController writes a whole sector, header, label and data, fed as the output task feeds it, and reads it back a revolution later, each record followed by 4 zero words, with no error and Read Only off (TriConBody.mu write and read tasks; P12, P13)") {
  const int         sectorWords = 2 + 4 + 10 + 4 + 1024 + 4;
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentPackFake   pack(PackGeometry::T80);
  TridentController controller(&scheduler, &wakeups);
  unsigned short    words[sectorWords];
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  runUntil(scheduler, pulseCycle(1));
  writeSector(scheduler, wakeups, controller);
  run(scheduler, 16 * WORD_CYCLES);
  CHECK(controller.status() == 2);
  CHECK(pack.read(0, 0, 2, DiskRecord::DATA, 1023) == sectorWord(2, 1023));
  runUntil(scheduler, pulseCycle(10));
  CHECK(readSector(scheduler, controller, words, sectorWords) == sectorWords);
  int index = 0;
  for (int record = 0; record < 3; record++) {
    for (int word = 0; word < RECORD_WORDS[record]; word++) {
      CHECK(words[index] == sectorWord(record, word));
      index++;
    }
    for (int word = 0; word < 4; word++) {
      CHECK(words[index] == 0);
      index++;
    }
  }
  CHECK((controller.status() & ~SECTOR_COUNT) == 0);
  CHECK((controller.status() & READ_ONLY) == 0);
}

class TridentRig {
public:
  TridentPackFake   pack0;
  TridentPackFake   pack1;
  Scheduler         scheduler;
  PriorityEncoder   wakeups;
  TridentController controller;

  TridentRig() :
  pack0(PackGeometry::T80),
  pack1(PackGeometry::T80),
  scheduler(),
  wakeups(),
  controller(&scheduler, &wakeups)
  {
    controller.loadPack(0, headerOnSector1(&pack0));
    controller.loadPack(1, &pack1);
    controller.reset();
    controller.startf(RUN_ENABLE_ON);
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
};

TEST_CASE("TridentController restored from a snapshot with its Scheduler and wakeups runs on as the one saved: drive 1 seeking, drive 0 selected and reading a header into the input FIFO and comparing it, a tag waiting in the output FIFO, WAIT and EMPTY holding the output wakeup, Run-Enable, the sector and the Trident events waiting") {
  const int  savedCycles = pulseCycle(1) + (firstGapWords() + 6) * WORD_CYCLES;
  const int  laterCycles = 2 * SECTOR_CYCLES;
  TridentRig saved;
  TridentRig restored;
  saved.controller.startf(RUN_ENABLE_ON);
  saved.controller.blockOutput();
  saved.controller.loadTag(SET_DRIVE | 1);
  saved.controller.loadTag(SET_CYLINDER | 100);
  saved.controller.loadTag(SET_DRIVE | 0);
  runUntil(saved.scheduler, pulseCycle(1));
  saved.controller.loadTag(CONTROL | READ);
  saved.controller.loadData(3);
  saved.controller.loadData(0123);
  saved.controller.loadData(0457);
  saved.controller.loadTag(SET_HEAD | 1);
  run(saved.scheduler, savedCycles - pulseCycle(1));
  saved.controller.waitForSector();
  saved.controller.waitForEmpty();
  REQUIRE(saved.controller.inputCount() > 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved.controller, restored.controller));
  CHECK(restored.controller.isRunEnabled());
  CHECK(restored.controller.drive(1)->isNotReady());
  for (int cycle = 0; cycle < laterCycles; cycle++) {
    saved.scheduler.cycle();
    restored.scheduler.cycle();
    REQUIRE(restored.controller.status() == saved.controller.status());
    REQUIRE(restored.controller.inputCount() == saved.controller.inputCount());
    REQUIRE(restored.wakeups.hasWakeup(Task::TRIDENT_OUTPUT) == saved.wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
    REQUIRE(restored.wakeups.hasWakeup(Task::TRIDENT_INPUT) == saved.wakeups.hasWakeup(Task::TRIDENT_INPUT));
    while (saved.controller.inputCount() > 0) {
      REQUIRE(restored.controller.takeInput() == saved.controller.takeInput());
    }
  }
  CHECK(restored.controller.drive(0)->head() == 1);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("TridentController restored from a snapshot taken in the middle of a Write, which waited in its output FIFO for the sector pulse, writes the rest of the same header into the pack of the drive selected, drive 1, as the one saved") {
  TridentRig saved;
  TridentRig restored;
  saved.controller.startf(RUN_ENABLE_ON);
  saved.controller.loadTag(SET_DRIVE | 1);
  saved.controller.loadTag(WAIT_FOR_SECTOR);
  run(saved.scheduler, 3 * WORD_CYCLES);
  saved.controller.loadTag(CONTROL | WRITE);
  saved.controller.loadData(Word16::fromInt(RECORD_WORDS[0] + 1));
  saved.controller.loadData(START_BIT);
  saved.controller.loadData(sectorWord(0, 0));
  saved.controller.loadData(sectorWord(0, 1));
  runUntil(saved.scheduler, pulseCycle(1) + (TridentController::FIRST_WRITE_GAP_WORDS + 4) * WORD_CYCLES);
  REQUIRE(saved.pack1.read(0, 0, 2, DiskRecord::HEADER, 0) == sectorWord(0, 0));
  REQUIRE(saved.pack1.read(0, 0, 2, DiskRecord::HEADER, 1) == 0);
  SnapshotCopy::copy(saved, &restored);
  run(saved.scheduler, SECTOR_CYCLES);
  run(restored.scheduler, SECTOR_CYCLES);
  CHECK(saved.pack1.read(0, 0, 2, DiskRecord::HEADER, 1) == sectorWord(0, 1));
  CHECK(restored.pack1.read(0, 0, 2, DiskRecord::HEADER, 1) == sectorWord(0, 1));
  CHECK(restored.pack0.read(0, 0, 2, DiskRecord::HEADER, 1) == 0);
  CHECK(restored.controller.status() == saved.controller.status());
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("TridentController restored from a snapshot has the errors it was saved with: Input Late, and Output Late with Sector Overflow (Trident memo section 4)") {
  TridentRig late;
  TridentRig lateRestored;
  TridentRig overflow;
  TridentRig overflowRestored;
  late.controller.loadTag(CONTROL | READ);
  late.controller.loadData(3);
  late.controller.loadTag(CONTROL | READ);
  late.controller.loadData(11);
  runUntil(late.scheduler, labelWordCycle(12));
  REQUIRE((late.controller.status() & INPUT_LATE) == INPUT_LATE);
  overflow.controller.loadTag(CONTROL | WRITE);
  overflow.controller.loadData(3);
  runUntil(overflow.scheduler, pulseCycle(1));
  overflow.controller.loadData(START_BIT);
  run(overflow.scheduler, 2 * WORD_CYCLES);
  REQUIRE((overflow.controller.status() & (OUTPUT_LATE | SECTOR_OVERFLOW)) == (OUTPUT_LATE | SECTOR_OVERFLOW));
  SnapshotCopy::copy(late, &lateRestored);
  SnapshotCopy::copy(overflow, &overflowRestored);
  CHECK(lateRestored.controller.status() == late.controller.status());
  CHECK(overflowRestored.controller.status() == overflow.controller.status());
}

TEST_CASE("TridentController restored from a snapshot taken while WAIT holds its output till the sector pulse runs the tag after it at the pulse, as the one saved (TriConBody.mu 'Wakeup control')") {
  TridentRig saved;
  TridentRig restored;
  saved.controller.loadTag(WAIT_FOR_SECTOR);
  run(saved.scheduler, 2 * WORD_CYCLES);
  saved.controller.loadTag(SET_HEAD | 1);
  SnapshotCopy::copy(saved, &restored);
  runUntil(restored.scheduler, pulseCycle(1));
  CHECK(restored.controller.drive(0)->head() == 0);
  run(restored.scheduler, 2 * WORD_CYCLES);
  CHECK(restored.controller.drive(0)->head() == 1);
}

TEST_CASE("TridentController restored from a snapshot taken after it read a sector's header reads its label next, as the one saved") {
  const unsigned short label = 0777;
  TridentRig           saved;
  TridentRig           restored;
  unsigned short       savedWords[5];
  unsigned short       restoredWords[5];
  saved.pack0.write(0, 0, 1, DiskRecord::LABEL, 0, label);
  restored.pack0.write(0, 0, 1, DiskRecord::LABEL, 0, label);
  saved.controller.loadTag(CONTROL | READ);
  saved.controller.loadData(3);
  run(saved.scheduler, blockWords(firstGapWords(), 2) * WORD_CYCLES);
  while (saved.controller.inputCount() > 0) {
    saved.controller.takeInput();
  }
  SnapshotCopy::copy(saved, &restored);
  saved.controller.loadTag(CONTROL | READ);
  saved.controller.loadData(2);
  restored.controller.loadTag(CONTROL | READ);
  restored.controller.loadData(2);
  run(saved.scheduler, blockWords(nextGapWords(), 1) * WORD_CYCLES);
  run(restored.scheduler, blockWords(nextGapWords(), 1) * WORD_CYCLES);
  REQUIRE(saved.controller.inputCount() == 5);
  REQUIRE(restored.controller.inputCount() == 5);
  for (int word = 0; word < 5; word++) {
    savedWords[word]    = saved.controller.takeInput();
    restoredWords[word] = restored.controller.takeInput();
    CHECK(restoredWords[word] == savedWords[word]);
  }
  CHECK(savedWords[0] == label);
}

TEST_CASE("TridentController runs one transfer for a Control tag with both READ and WRITE, the Write, as the TriCon counts the words of every transfer with one word counter: it writes the header and reads nothing (TriCon schematic sheets 13 and 16)") {
  TridentRig rig;
  rig.controller.loadTag(CONTROL | READ | WRITE);
  rig.controller.loadData(3);
  rig.controller.loadData(START_BIT);
  rig.controller.loadData(0111);
  rig.controller.loadData(0222);
  run(rig.scheduler, 2 * blockWords(firstGapWords(), 2) * WORD_CYCLES);
  CHECK(rig.controller.inputCount() == 0);
  CHECK(rig.pack0.read(0, 0, 1, DiskRecord::HEADER, 0) == 0111);
  CHECK(rig.pack0.read(0, 0, 1, DiskRecord::HEADER, 1) == 0222);
}

TEST_CASE("TridentController saves the transfer under way as one state: 0 none, 1 and 2 a Read before its count and after it, 3, 4 and 5 a Write before its count, before its start bit and at its data") {
  TridentRig reading;
  TridentRig writing;
  runUntil(reading.scheduler, pulseCycle(1) + WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(reading.controller).at("transfer").number() == 0);
  reading.controller.loadTag(CONTROL | READ);
  run(reading.scheduler, 2 * WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(reading.controller).at("transfer").number() == 1);
  reading.controller.loadData(3);
  run(reading.scheduler, (firstGapWords() + 2) * WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(reading.controller).at("transfer").number() == 2);
  runUntil(writing.scheduler, pulseCycle(1) + WORD_CYCLES);
  writing.controller.loadTag(CONTROL | WRITE);
  run(writing.scheduler, 2 * WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(writing.controller).at("transfer").number() == 3);
  writing.controller.loadData(3);
  run(writing.scheduler, (firstGapWords() + 2) * WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(writing.controller).at("transfer").number() == 4);
  writing.controller.loadData(START_BIT);
  writing.controller.loadData(0111);
  writing.controller.loadData(0222);
  run(writing.scheduler, 2 * WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(writing.controller).at("transfer").number() == 5);
}
