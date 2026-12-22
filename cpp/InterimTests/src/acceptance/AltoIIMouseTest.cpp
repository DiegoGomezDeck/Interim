#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/TridentBoard.hpp"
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
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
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
    Alto              alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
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
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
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
    Alto              alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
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

TEST_SUITE_END();
