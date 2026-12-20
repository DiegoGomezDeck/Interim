#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/SpruceServerRun.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"

#include <algorithm>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_SPRUCE_SERVER = !SpruceServerRun::present() || !AltoFonts::present();
static const bool LONG_SKIPPED          = WITHOUT_SPRUCE_SERVER || !LongAcceptanceTests::requested();
static const int  EXECUTIVE_CYCLE       = 80000000;
static const int  TEST_NUMBER_CYCLE     = 100000000;
static const int  POLL_CYCLES           = 1000000;

static void clickRed(SpruceServerRun& run, int downCycle, int upCycle) {
  run.runUntil(downCycle);
  run.devices().mouseButtonDown(MouseButton::RED);
  run.runUntil(upCycle);
  run.devices().mouseButtonUp(MouseButton::RED);
}

static void runUntilShown(SpruceServerRun& run, const ScreenText& screen, const std::string& label, const std::string& value, int capCycle) {
  while (run.cycle() < capCycle && !screen.showsField(label, value)) {
    run.runUntil(std::min(run.cycle() + POLL_CYCLES, capCycle));
  }
}

TEST_CASE("OrbitTest on spruce-server-1/-2, test 0: \"orbittest\" typed at the Executive from microcycle 80000000 and test number 0 from 100000000, the mouse moved by (125, -73) onto 'Single step' at 105000000 and clicked with RED from 115000000 to 116000000, the screen reads in Gacha10, by 128700000 (ContrAlto 2's 117000000 and 10 %), Passes 1, Errors 0, INCON 0, Behind 0, stableROS 1, badROS 0 and IACS 0 (OrbitTest doc, test 0; ContrAlto 2 oracle screen at 140000000); written to build/InterimTests/orbittest-0.png" * doctest::skip(LONG_SKIPPED)) {
  const int        moveCycle      = 105000000;
  const int        redDownCycle   = 115000000;
  const int        redUpCycle     = 116000000;
  const int        capCycle       = 128700000;
  const ALFont     gacha10        = ALFontFile::read(AltoFonts::gacha10());
  SpruceServerRun  run(capCycle);
  const ScreenText screen(run.frameBuffer(), gacha10);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::O, AltoKey::R, AltoKey::B, AltoKey::I, AltoKey::T, AltoKey::T, AltoKey::E, AltoKey::S, AltoKey::T, AltoKey::RETURN });
  run.typeAt(TEST_NUMBER_CYCLE, { AltoKey::DIGIT_0, AltoKey::RETURN });
  run.runUntil(moveCycle);
  run.moveMouse(125, -73);
  clickRed(run, redDownCycle, redUpCycle);
  runUntilShown(run, screen, "Passes", "1.", capCycle);
  const std::string png = run.writeScreen("orbittest-0.png");
  MESSAGE("OrbitTest's test 0 is in " << png << " at microcycle " << run.cycle());
  CHECK(screen.showsField("Passes", "1."));
  CHECK(screen.showsField("Errors", "0."));
  CHECK(screen.showsField("INCON", "0b"));
  CHECK(screen.showsField("Behind", "0b"));
  CHECK(screen.showsField("stableROS", "1b"));
  CHECK(screen.showsField("badROS", "0b"));
  CHECK(screen.showsField("IACS", "0b"));
}

TEST_SUITE_END();
