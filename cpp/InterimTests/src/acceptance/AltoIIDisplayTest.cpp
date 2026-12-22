#include "doctest.h"

#include "acceptance/InterimOutputs.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <filesystem>
#include <iostream>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk") || !AltoFonts::present();

static int blackPixels(const FrameBuffer& frame, int width, int height) {
  int black = 0;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      black += frame.isBlack(x, y) ? 1 : 0;
    }
  }
  return black;
}

TEST_CASE("Alto II screen booting xmsmall.dsk: after 60000000 microcycles the Executive is up and the screen shows, in Gacha12, its banner, \"Alto Executive/12\" and \"OS Version 18/16\", and its 16x16 arrow cursor, 51 black pixels, its tip on the top scanline at its left edge, cursor Y 0 on the top row (manual 4.4): DVT wakes at the beginning of vertical retrace (manual 4.2), with VBLANKPULSE (216339G sheet 7 a19d), so MRT steps YPOS, BIAS-Y as DVT sets it (AltoIICode3.mu, BIAS 177700 in AltoConsts23.mu), 34 times before the even field's first visible scanline, as unpatched ContrAlto 2 shows it (Interim 685c2bc 4 scanlines down); written to build/InterimTests/display.png" * doctest::skip(WITHOUT_XMSMALL)) {
  const int            cycles       = 60000000;
  const int            cursorSide   = 16;
  const int            cursorTop    = 0;
  const int            cursorPixels = 51;
  const ALFont         gacha12      = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  DiskPackFile         pack(AltoIIDisks::path("xmsmall.dsk"));
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  SteadyClock          clock;
  CycleProgress        progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  alto.loadPack(DiskUnit::DP0, &pack);
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.machine()->cycle();
    progress.cycled();
  }
  const std::string png = InterimOutputs::path("display.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Alto screen is in " << png);
  const ScreenText screen(alto.frameBuffer(), gacha12);
  CHECK(screen.shows("Alto Executive/12"));
  CHECK(screen.shows("OS Version 18/16"));
  CHECK(alto.frameBuffer().isBlack(0, cursorTop));
  CHECK(blackPixels(alto.frameBuffer(), cursorSide, cursorTop + cursorSide) == cursorPixels);
  CHECK(blackPixels(alto.frameBuffer(), FrameBuffer::WIDTH, FrameBuffer::HEIGHT) > cursorPixels);
  CHECK(std::filesystem::is_regular_file(png));
}

TEST_SUITE_END();
