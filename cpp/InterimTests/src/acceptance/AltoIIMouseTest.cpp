#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AIMMouse.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseHand.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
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
  const unsigned short      origin = 0;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoHardware              alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.connectMouse(devices.mouse());
  run(alto, WARMUP + MOVE_CYCLES);
  CHECK(mainMemory.read(MOUSEX) == origin);
  CHECK(mainMemory.read(MOUSEY) == origin);
}

TEST_CASE("Alto II MRT microcode adds a host's mouse motion, turned by MouseHand, to MOUSEX and MOUSEY (424B, 425B): (+2,+2) gives 2, 2 and (-1,+1) gives 177777, 1, as MRT's TX1 to TX8 and M00 add the moves (AltoIICode3.mu)" * doctest::skip(WITHOUT_PROMS)) {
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
    AltoHardware alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS);
    MouseHand    hand(devices.mouse());
    alto.connectMouse(devices.mouse());
    run(alto, WARMUP);
    hand.move(dxs[move], dys[move]);
    hand.run(&alto, MOVE_CYCLES);
    CHECK(mainMemory.read(MOUSEX) == mouseXs[move]);
    CHECK(mainMemory.read(MOUSEY) == mouseYs[move]);
  }
}

TEST_CASE("MouseHand runs AltoHardware the cycles it is given and turns AIMMouse between them: MRT adds a (-20, +30) move to MOUSEX and MOUSEY, 177754 and 30, within half a field, 49000 cycles" * doctest::skip(WITHOUT_PROMS)) {
  const int                 halfField = 49000;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoHardware              alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS);
  AIMMouse                  mouse;
  MouseHand                 hand(&mouse);
  alto.connectMouse(&mouse);
  run(alto, WARMUP);
  hand.move(-20, 30);
  hand.run(&alto, halfField);
  CHECK(alto.clock()->cycles() == WARMUP + halfField);
  CHECK_FALSE(hand.isMoving());
  run(alto, MRT_WAKEUP_CYCLES);
  CHECK(mainMemory.read(MOUSEX) == 0177754);
  CHECK(mainMemory.read(MOUSEY) == 30);
}

TEST_CASE("Alto II MRT microcode adds the diagonal codes AIMMouse reads when both encoders turned a count between two reads, as TX4, TX5, TX7 and TX8 do: (+1,+1), (-1,-1) and (+1,-1) as they are, (-1,+1) as 177777, 2: TX5, whose comment says Y=1, X=-1, adds 2 to MOUSEY (AltoIICode3.mu), which ContrAlto 2 never shows as it never hands out a diagonal code" * doctest::skip(WITHOUT_PROMS)) {
  const int                 moves          = 4;
  const int                 dxs[moves]     = { 1, -1, 1, -1 };
  const int                 dys[moves]     = { 1, -1, -1, 1 };
  const unsigned short      mouseXs[moves] = { 1, 0177777, 1, 0177777 };
  const unsigned short      mouseYs[moves] = { 1, 0177777, 0177777, 2 };
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  for (int move = 0; move < moves; move++) {
    InputDevices devices;
    AudioDAC     dac(&devices);
    XMMainMemory mainMemory(&dac);
    AltoHardware alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS);
    AIMMouse     mouse;
    alto.connectMouse(&mouse);
    run(alto, WARMUP);
    mouse.move(dxs[move], dys[move]);
    run(alto, MOVE_CYCLES);
    CHECK(mainMemory.read(MOUSEX) == mouseXs[move]);
    CHECK(mainMemory.read(MOUSEY) == mouseYs[move]);
  }
}

TEST_SUITE_END();
