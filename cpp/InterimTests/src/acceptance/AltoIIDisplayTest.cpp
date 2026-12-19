#include "doctest.h"

#include "acceptance/InterimOutputs.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"

#include <filesystem>
#include <iostream>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");

static int blackPixels(const FrameBuffer& frame, int width, int height) {
  int black = 0;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      black += frame.isBlack(x, y) ? 1 : 0;
    }
  }
  return black;
}

TEST_CASE("Alto II screen booting xmsmall.dsk: after 60000000 microcycles the Executive is up and the frame equals ContrAlto 2's pixel for pixel: its banner, the prompt and the 16x16 arrow cursor, 51 black pixels, at its left edge 4 scanlines down: DVT wakes at VSYNC, so MRT steps YPOS 2 times less before the first visible scanline than when ContrAlto 2 wakes DVT as the field ends; written to build/InterimTests/display.png" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 cycles         = 60000000;
  const unsigned int        contrAltoFrame = 0xF18CF414u;
  const int                 cursorSide     = 16;
  const int                 cursorTop      = 4;
  const int                 cursorPixels   = 51;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  SteadyClock               clock;
  CycleProgress             progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.cycle();
    progress.cycled();
  }
  const std::string png = InterimOutputs::path("display.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Alto screen is in " << png);
  CHECK(AltoIIHashes::frame(alto.frameBuffer()) == contrAltoFrame);
  CHECK(blackPixels(alto.frameBuffer(), cursorSide, cursorTop) == 0);
  CHECK(blackPixels(alto.frameBuffer(), cursorSide, cursorTop + cursorSide) == cursorPixels);
  CHECK(blackPixels(alto.frameBuffer(), FrameBuffer::WIDTH, FrameBuffer::HEIGHT) > cursorPixels);
  CHECK(std::filesystem::is_regular_file(png));
}

TEST_SUITE_END();
