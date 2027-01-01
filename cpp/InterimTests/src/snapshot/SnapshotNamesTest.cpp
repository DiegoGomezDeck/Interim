#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "snapshot/SnapshotEntries.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "system/AltoISystem.hpp"
#include "system/AltoSystem.hpp"

#include <algorithm>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>


static const std::string ALTO_I_MEMORY = R"(
main memory/words
processor/memory interface/oddWord
)";

static const std::string ALTO_II_XM_MEMORY = R"(
main memory/boards/words
main memory/boards/checkBits
main memory/bankRegisters
main memory/error logic/MEAR
main memory/error logic/MESR
main memory/error logic/MECR
main memory/error logic/TFIRST
main memory/error logic/TESTMODE
processor/memory interface/refresh
processor/memory interface/otherWord
processor/memory interface/nextIsOtherWord
)";

static const std::string EVERY_ALTO = R"(
input devices/keyboard/depressed
input devices/UTILIN/depressed
input devices/mouse/xPhase
input devices/mouse/yPhase
input devices/mouse/previousLines
paced input/boot keys/held
paced input/boot keys/unread
paced input/pacer/changes/count
paced input/pacer/changes/changes
paced input/pacer/key settling/settlingCycles
paced input/pacer/holdCycles
paced input/pacer/heldCycles
paced input/pacer/keysDown
paced input/pacer/mouseButtonsDown
paced input/pacer/keysetKeysDown
paced input/pasted text/count
paced input/pasted text/keystrokes
paced input/pasted text/afterCarriageReturn
paced input/mouse hand/X/counts
paced input/mouse hand/X/turnCycles
paced input/mouse hand/X/cyclesToTurn
paced input/mouse hand/X/cyclesToMinus
paced input/mouse hand/X/cyclesToPlus
paced input/mouse hand/Y/counts
paced input/mouse hand/Y/turnCycles
paced input/mouse hand/Y/cyclesToTurn
paced input/mouse hand/Y/cyclesToMinus
paced input/mouse hand/Y/cyclesToPlus
paced input/mouse hand/xTurnedLast
processor/registers/R
processor/registers/S
processor/registers/T
processor/registers/L
processor/registers/M
processor/registers/IR
processor/registers/ALUC0
processor/registers/SKIP
processor/registers/CARRY
processor/control RAM/words
processor/control RAM/selectsROM
processor/control RAM/bank
processor/control RAM/address
processor/control RAM/readsHighHalf
processor/microinstruction banks/banks
processor/microinstruction banks/resetModeRegister
processor/RAM-related functions/switchesMode
processor/RAM-related functions/writesRAM
processor/RAM-related functions/readsRAM
processor/RAM-related functions/systemClockStop
processor/S register functions/banks
processor/emulator functions/softwareBootRequested
processor/memory interface/MAR
processor/memory interface/task
processor/memory interface/extended
processor/memory interface/referencing
processor/memory interface/cycle
processor/memory interface/firstWord
processor/priority encoder/wakeup
processor/MPC
processor/currentTask
processor/onDeckTask
processor/onDeckAddress
processor/switchesTask
processor/resetCyclesLeft
processor/halted
processor/haltReason
scheduler/now
scheduler/waiting
scheduler/events/display DWT wakeup clock/turn
scheduler/events/display DWT wakeup clock/time
scheduler/events/disk sector pulse/turn
scheduler/events/disk sector pulse/time
scheduler/events/display vertical blank scanline/turn
scheduler/events/display vertical blank scanline/time
scheduler/events/disk word time/turn
scheduler/events/disk carry/turn
scheduler/events/disk SECLATE/turn
scheduler/events/disk ready one-shot/turn
scheduler/events/disk drive 0 seek end/turn
scheduler/events/disk drive 1 seek end/turn
scheduler/events/disk STROBON/turn
scheduler/events/disk STSKENA/turn
scheduler/events/disk WAKEKWDT'/turn
scheduler/events/Ethernet word transmission/turn
scheduler/events/Ethernet carrier sense/turn
scheduler/events/Ethernet word arrival/turn
scheduler/events/display VBLANKPULSE/turn
scheduler/events/display VBLANK' rise/turn
scheduler/events/display EVENFIELD/turn
scheduler/events/display CURT wakeup clock/turn
scheduler/events/display HSYNC fall/turn
scheduler/events/display HBLANK/turn
scheduler/events/display word time/turn
scheduler/events/display CLRBUF/turn
scheduler/events/display LOADIB/turn
scheduler/events/Trident sector pulse/turn
scheduler/events/Trident output word time/turn
scheduler/events/Trident read word time/turn
scheduler/events/Trident drive 0 seek end/turn
scheduler/events/Trident drive 1 seek end/turn
scheduler/events/Trident drive 2 seek end/turn
scheduler/events/Trident drive 3 seek end/turn
scheduler/events/Trident drive 4 seek end/turn
scheduler/events/Trident drive 5 seek end/turn
scheduler/events/Trident drive 6 seek end/turn
scheduler/events/Trident drive 7 seek end/turn
scheduler/events/Orbit refresh timer/turn
scheduler/events/ROS line sync/turn
disk/drive 0/cylinder
disk/drive 0/destinationCylinder
disk/drive 0/seeking
disk/drive 0/head
disk/drive 0/sector
disk/drive 0/modified
disk/drive 0/syncWordTimes
disk/drive 0/words
disk/drive 1/cylinder
disk/drive 1/destinationCylinder
disk/drive 1/seeking
disk/drive 1/head
disk/drive 1/sector
disk/drive 1/modified
disk/drive 1/syncWordTimes
disk/drive 1/words
disk/selectsDrive1
disk/sector
disk/sectorWordTime
disk/wordTimesLeft
disk/KSTAT
disk/SECLATE
disk/readyOneShot
disk/XFEROFF
disk/WDINHIB
disk/WFFO
disk/SENDADR
disk/bitCounterEnabled
disk/WDINIT
disk/WDDONE
disk/kdataLoaded
disk/syncWordWritten
disk/inputData
disk/KDATA
disk/KADR
disk/record
disk/dataTransfer
disk/STROBON
disk/restore
Ethernet/hostAddress
Ethernet/packet transceiver/outgoing packet/length
Ethernet/packet transceiver/outgoing packet/words
Ethernet/packet transceiver/incoming packet/length
Ethernet/packet transceiver/incoming packet/words
Ethernet/packet transceiver/incomingWord
Ethernet/packet transceiver/carrier
Ethernet/inputState
Ethernet/outputState
Ethernet/INGONE
Ethernet/OUTGONE
Ethernet/IOCMD
Ethernet/outputBusy
Ethernet/inputBusy
Ethernet/countdownWakeup
Ethernet/endOfTransmission
Ethernet/collision
Ethernet/packetEnd
Ethernet/dataLate
Ethernet/writeLatchFull
Ethernet/writeLatch
Ethernet/FIFO/count
Ethernet/FIFO/words
display/FIFO/RAM
display/FIFO/RA
display/FIFO/WA
display/intermediateBuffer
display/intermediateBufferFull
display/ddrCycle
display/frame buffer/words
display/EVENFIELD
display/VBLANK
display/blankScanlines
display/scanline
display/word
display/dwtBlock
display/dhtBlock
display/curtWakeup
display/curtBlock
display/lowRes
display/whiteOnBlack
display/modeLoaded
display/lowResLoaded
display/whiteOnBlackLoaded
display/cursorX
display/cursor
Trident/drive 0/cylinder
Trident/drive 0/destinationCylinder
Trident/drive 0/seeking
Trident/drive 0/head
Trident/drive 0/deviceCheck
Trident/drive 0/headOverflow
Trident/drive 1/cylinder
Trident/drive 1/destinationCylinder
Trident/drive 1/seeking
Trident/drive 1/head
Trident/drive 1/deviceCheck
Trident/drive 1/headOverflow
Trident/drive 2/cylinder
Trident/drive 2/destinationCylinder
Trident/drive 2/seeking
Trident/drive 2/head
Trident/drive 2/deviceCheck
Trident/drive 2/headOverflow
Trident/drive 3/cylinder
Trident/drive 3/destinationCylinder
Trident/drive 3/seeking
Trident/drive 3/head
Trident/drive 3/deviceCheck
Trident/drive 3/headOverflow
Trident/drive 4/cylinder
Trident/drive 4/destinationCylinder
Trident/drive 4/seeking
Trident/drive 4/head
Trident/drive 4/deviceCheck
Trident/drive 4/headOverflow
Trident/drive 5/cylinder
Trident/drive 5/destinationCylinder
Trident/drive 5/seeking
Trident/drive 5/head
Trident/drive 5/deviceCheck
Trident/drive 5/headOverflow
Trident/drive 6/cylinder
Trident/drive 6/destinationCylinder
Trident/drive 6/seeking
Trident/drive 6/head
Trident/drive 6/deviceCheck
Trident/drive 6/headOverflow
Trident/drive 7/cylinder
Trident/drive 7/destinationCylinder
Trident/drive 7/seeking
Trident/drive 7/head
Trident/drive 7/deviceCheck
Trident/drive 7/headOverflow
Trident/output FIFO/words/count
Trident/output FIFO/words/words
Trident/output FIFO/tagBits/count
Trident/output FIFO/tagBits/words
Trident/input FIFO/count
Trident/input FIFO/words
Trident/selectedDrive
Trident/sector
Trident/runEnable
Trident/outputHeld
Trident/waitingForSector
Trident/waitingForEmpty
Trident/transfer
Trident/readWords
Trident/readIndex
Trident/record
Trident/comparedWords
Trident/compareDone
Trident/inputLate
Trident/compareError
Trident/writeWords
Trident/writeIndex
Trident/outputLate
Trident/sectorOverflow
Orbit/RUN
Orbit/REFRESH
Orbit/IACS
Orbit/GOAWAY
Orbit/SLOTTAKE
Orbit/statusAddress
Orbit/FA
Orbit/band buffer A/words
Orbit/band buffer B/words
Orbit/imagesInBufferB
Orbit/INCON
Orbit/BEHIND
Orbit/outputX
Orbit/outputWord
Orbit/ROB
Orbit/INK
Orbit/x
Orbit/y
Orbit/height
Orbit/DBC
Orbit/width
Orbit/characterX
Orbit/characterY
Orbit/bitsMerged
ROS adapter/lastCommand
ROS adapter/bufferUnderflow
ROS adapter/packetsOK
ROS adapter/scales
ROS adapter/bitClock
ROS adapter/motorSpeed
ROS adapter/lineSyncDelay
ROS adapter/pageSyncDelay
ROS adapter/videoGate
ROS adapter/scanLine
ROS adapter/videoLine
ROS adapter/lastData
Dover/state
Dover/externalCommand1
Dover/printMode
Dover/scanLine
Dover/sheetRequested
Dover/countH
Dover/runoutCycles
Dover/videoOn
Dover/cycleEnded
Dover/cycleFedSheet
Dover/holdsPage
Dover/page/words
Dover/page/bitsPerInch
)";

static std::vector<std::string> namesIn(const std::string& lines) {
  std::istringstream       text(lines);
  std::vector<std::string> names;
  std::string              name;
  while (std::getline(text, name)) {
    if (!name.empty()) {
      names.push_back(name);
    }
  }
  std::sort(names.begin(), names.end());
  return names;
}

static std::string namesOnlyIn(const std::vector<std::string>& some, const std::vector<std::string>& others) {
  std::vector<std::string> only;
  std::string              lines;
  std::set_difference(some.begin(), some.end(), others.begin(), others.end(), std::back_inserter(only));
  for (const std::string& name : only) {
    lines += name + "\n";
  }
  return lines;
}

static PROMImagesFake blankPROMsOf(const AltoSystem& system) {
  const int      constantPROMs  = 4;
  const int      constantWords  = 256;
  const int      dispatchWords  = 256;
  PROMImagesFake proms;
  for (int prom = 0; prom < system.microcodePROMs().proms(); prom++) {
    proms.erase(system.microcodePROMs().prom(prom), system.microcodePROMs().nibbles());
  }
  for (int prom = 0; prom < constantPROMs; prom++) {
    proms.erase(system.constantPROMs().prom(prom), constantWords);
  }
  proms.erase(system.dispatchPROMChip().prom(), dispatchWords);
  return proms;
}

static void putAPageHalfPrintedIn(Alto* alto) {
  SnapshotEntries printing = SnapshotEntries::savedBy(*alto);
  printing.at("Dover").at("holdsPage") = SnapshotEntries::number(1);
  printing.restore(alto);
}

static std::vector<std::string> namesSavedBy(const AltoSystem& system) {
  const PROMImagesFake       proms = blankPROMsOf(system);
  const OneKRAMConfiguration controlRAM;
  Alto                       alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none());
  putAPageHalfPrintedIn(&alto);
  std::vector<std::string> names = SnapshotEntries::savedBy(alto).paths();
  std::sort(names.begin(), names.end());
  return names;
}

static void checkNames(const AltoSystem& system, const std::string& listed) {
  const std::vector<std::string> saved = namesSavedBy(system);
  const std::vector<std::string> names = namesIn(listed);
  INFO("the names are part of the snapshot files people keep: go on reading an old name when its field changes, and add a new name to the list");
  CHECK(namesOnlyIn(names, saved) == "");
  CHECK(namesOnlyIn(saved, names) == "");
}

TEST_CASE("Alto II XM saves in a snapshot every name on this list, and no other, as the snapshots made by earlier versions are read by those names") {
  checkNames(AltoIIXMSystem(), ALTO_II_XM_MEMORY + EVERY_ALTO);
}

TEST_CASE("Alto I saves in a snapshot every name on this list, and no other: those of an Alto II XM but for its main memory and the interface to it") {
  checkNames(AltoISystem(), ALTO_I_MEMORY + EVERY_ALTO);
}
