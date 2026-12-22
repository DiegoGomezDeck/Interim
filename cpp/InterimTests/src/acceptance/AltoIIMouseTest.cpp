#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/DecodedMouse.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AIMMouse.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseHand.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_PROMS     = !AltoIIPROMs::present();
static const bool WITHOUT_XMSMALL   = WITHOUT_PROMS || !AltoIIDisks::present("xmsmall.dsk");
static const int  MOUSEX            = 0424;
static const int  MOUSEY            = 0425;
static const int  WARMUP            = 300000;
static const int  MOVE_CYCLES       = 200000;
static const int  MRT_WAKEUP_CYCLES = 224;

static void run(AltoHardware& alto, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.cycle();
  }
}

TEST_CASE("Alto II MRT microcode leaves MOUSEX and MOUSEY (424B, 425B) at 0 while the mouse is still, with no pack in the drives" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned short origin     = 0;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  const MainMemory&    mainMemory = *alto.mainMemory();
  run(*alto.machine(), WARMUP + MOVE_CYCLES);
  CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == origin);
  CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == origin);
}

TEST_CASE("Alto II MRT microcode adds a host's mouse motion, turned by MouseHand, to MOUSEX and MOUSEY (424B, 425B): (+2,+2) gives 2, 2 and (-1,+1) gives 177777, 1, as MRT's TX1 to TX8 and M00 add the moves (AltoIICode3.mu)" * doctest::skip(WITHOUT_PROMS)) {
  const int            moves          = 2;
  const int            dxs[moves]     = { 2, -1 };
  const int            dys[moves]     = { 2, 1 };
  const unsigned short mouseXs[moves] = { 2, 0177777 };
  const unsigned short mouseYs[moves] = { 2, 1 };
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  for (int move = 0; move < moves; move++) {
    Alto              alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
    const MainMemory& mainMemory = *alto.mainMemory();
    MouseHand         hand(alto.devices()->mouse());
    run(*alto.machine(), WARMUP);
    hand.move(dxs[move], dys[move]);
    hand.run(alto.machine(), MOVE_CYCLES);
    CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == mouseXs[move]);
    CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == mouseYs[move]);
  }
}

TEST_CASE("MouseHand runs AltoHardware the cycles it is given and turns AIMMouse between them: MRT adds a (-20, +30) move to MOUSEX and MOUSEY, 177754 and 30, within half a field, 49000 cycles" * doctest::skip(WITHOUT_PROMS)) {
  const int            halfField  = 49000;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  const MainMemory&    mainMemory = *alto.mainMemory();
  AIMMouse             mouse;
  MouseHand            hand(&mouse);
  alto.machine()->connectMouse(&mouse);
  run(*alto.machine(), WARMUP);
  hand.move(-20, 30);
  hand.run(alto.machine(), halfField);
  CHECK(alto.cycles() == WARMUP + halfField);
  CHECK_FALSE(hand.isMoving());
  run(*alto.machine(), MRT_WAKEUP_CYCLES);
  CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == 0177754);
  CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == 30);
}

TEST_CASE("Alto II MRT microcode adds the diagonal codes AIMMouse reads when both encoders turned a count between two reads, as TX4, TX5, TX7 and TX8 do: (+1,+1), (-1,-1) and (+1,-1) as they are, (-1,+1) as 177777, 2: TX5, whose comment says Y=1, X=-1, adds 2 to MOUSEY (AltoIICode3.mu), which ContrAlto 2 never shows as it never hands out a diagonal code" * doctest::skip(WITHOUT_PROMS)) {
  const int            moves          = 4;
  const int            dxs[moves]     = { 1, -1, 1, -1 };
  const int            dys[moves]     = { 1, -1, -1, 1 };
  const unsigned short mouseXs[moves] = { 1, 0177777, 1, 0177777 };
  const unsigned short mouseYs[moves] = { 1, 0177777, 0177777, 2 };
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  for (int move = 0; move < moves; move++) {
    Alto              alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
    const MainMemory& mainMemory = *alto.mainMemory();
    AIMMouse          mouse;
    alto.machine()->connectMouse(&mouse);
    run(*alto.machine(), WARMUP);
    mouse.move(dxs[move], dys[move]);
    run(*alto.machine(), MOVE_CYCLES);
    CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == mouseXs[move]);
    CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == mouseYs[move]);
  }
}

static const int ARRIVALS                    = 8;
static const int CYCLES_TO_ARRIVAL[ARRIVALS] = { 101, 61007, 40009, 23, 7001, 97003, 331, 18013 };

static void moveIrregularly(MouseHand& hand, AltoHardware& alto, int moves, int dx, int dy) {
  for (int move = 0; move < moves; move++) {
    hand.move(dx, dy);
    hand.run(&alto, CYCLES_TO_ARRIVAL[move % ARRIVALS]);
  }
  while (hand.isMoving()) {
    hand.run(&alto, MRT_WAKEUP_CYCLES);
  }
  run(alto, 2 * MRT_WAKEUP_CYCLES);
}

TEST_CASE("Alto II MRT microcode adds to MOUSEX and MOUSEY (424B, 425B) every count of diagonal moves that arrive at irregular times, the way up too, (-9,+9), where TX5 would add 2 to MOUSEY for a count of both encoders between two reads" * doctest::skip(WITHOUT_PROMS)) {
  const int            moves     = 40;
  const int            ways      = 4;
  const int            dxs[ways] = { 9, -9, 9, -9 };
  const int            dys[ways] = { 9, -9, -9, 9 };
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  for (int way = 0; way < ways; way++) {
    Alto              alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
    const MainMemory& mainMemory = *alto.mainMemory();
    MouseHand         hand(alto.devices()->mouse());
    run(*alto.machine(), WARMUP);
    moveIrregularly(hand, *alto.machine(), moves, dxs[way], dys[way]);
    CAPTURE(way);
    CHECK((short) mainMemory.read(MOUSEX, Task::EMULATOR, false) == moves * dxs[way]);
    CHECK((short) mainMemory.read(MOUSEY, Task::EMULATOR, false) == moves * dys[way]);
  }
}

TEST_CASE("MRT reads every count of diagonal moves that arrive at irregular times, and none of both encoders at once, while an Alto II boots xmsmall.dsk: the display and the disk hold MRT up to 373 cycles from one MOUSE read to the next" * doctest::skip(WITHOUT_XMSMALL)) {
  const int            moves = 600;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  DiskPackFile         pack(AltoIIDisks::path("xmsmall.dsk"));
  AIMMouse             mouse;
  DecodedMouse         decoded(&mouse);
  MouseHand            hand(&mouse);
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.machine()->connectMouse(&decoded);
  run(*alto.machine(), WARMUP);
  moveIrregularly(hand, *alto.machine(), moves, -20, 20);
  CHECK(decoded.xCounts() == moves * -20);
  CHECK(decoded.yCounts() == moves * 20);
  CHECK(decoded.diagonals() == 0);
}

TEST_SUITE_END();
