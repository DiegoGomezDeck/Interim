#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_PROMS = !AltoIIPROMs::present();
static const int  MOUSEX        = 0424;
static const int  MOUSEY        = 0425;
static const int  WARMUP        = 300000;
static const int  MOVE_CYCLES   = 200000;

static void run(AltoII& alto, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.cycle();
  }
}

TEST_CASE("Alto II MRT microcode leaves MOUSEX and MOUSEY (424B, 425B) at 0 while the mouse is still, with no pack in the drives" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned short      origin = 0;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS);
  alto.configureDispatchPROM(dispatch.prom());
  alto.connectMouse(devices.mouse());
  run(alto, WARMUP + MOVE_CYCLES);
  CHECK(mainMemory.read(MOUSEX) == origin);
  CHECK(mainMemory.read(MOUSEY) == origin);
}

TEST_CASE("Alto II MRT microcode adds a host's mouse motion to MOUSEX and MOUSEY (424B, 425B): (+2,+2) gives 2, 2 and (-1,+1) gives 177777, 1, as MRT's TX1 to TX8 and M00 add the moves (AltoIICode3.mu)" * doctest::skip(WITHOUT_PROMS)) {
  const int                 moves          = 2;
  const int                 dxs[moves]     = { 2, -1 };
  const int                 dys[moves]     = { 2, 1 };
  const unsigned short      mouseXs[moves] = { 2, 0177777 };
  const unsigned short      mouseYs[moves] = { 2, 1 };
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  for (int move = 0; move < moves; move++) {
    InputDevices devices;
    AudioDAC     dac(&devices);
    XMMainMemory mainMemory(&dac);
    AltoII       alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS);
    alto.configureDispatchPROM(dispatch.prom());
    alto.connectMouse(devices.mouse());
    run(alto, WARMUP);
    devices.mouseMoved(dxs[move], dys[move]);
    run(alto, MOVE_CYCLES);
    CHECK(mainMemory.read(MOUSEX) == mouseXs[move]);
    CHECK(mainMemory.read(MOUSEY) == mouseYs[move]);
  }
}

TEST_SUITE_END();
