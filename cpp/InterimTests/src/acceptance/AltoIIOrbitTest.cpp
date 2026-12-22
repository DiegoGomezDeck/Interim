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
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_SPRUCE_SERVER = !SpruceServerRun::present() || !AltoFonts::present();
static const bool LONG_SKIPPED          = WITHOUT_SPRUCE_SERVER || !LongAcceptanceTests::requested();
static const int  EXECUTIVE_CYCLE       = 80000000;
static const int  TEST_NUMBER_CYCLE     = 100000000;
static const int  TO_SINGLE_STEP_CYCLE  = 105000000;
static const int  RED_DOWN_CYCLE        = 115000000;
static const int  RED_UP_CYCLE          = 116000000;
static const int  POLL_CYCLES           = 1000000;
static const int  BLOCK_CYCLES          = 80000000;

struct OrbitTestField {
  const char* label;
  const char* value;
};

struct OrbitTestBlock {
  int                         startCycle;
  std::vector<AltoKey>        test;
  std::vector<AltoKey>        parameterSet;
  bool                        secondStep;
  std::vector<OrbitTestField> fields;
};

static void clickRed(SpruceServerRun& run, int downCycle, int upCycle) {
  run.runUntil(downCycle);
  run.devices().mouseButtonDown(MouseButton::RED);
  run.runUntil(upCycle);
  run.devices().mouseButtonUp(MouseButton::RED);
}

static void stepTest0(SpruceServerRun& run) {
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::O, AltoKey::R, AltoKey::B, AltoKey::I, AltoKey::T, AltoKey::T, AltoKey::E, AltoKey::S, AltoKey::T, AltoKey::RETURN });
  run.typeAt(TEST_NUMBER_CYCLE, { AltoKey::DIGIT_0, AltoKey::RETURN });
  run.runUntil(TO_SINGLE_STEP_CYCLE);
  run.moveMouse(125, -73);
  clickRed(run, RED_DOWN_CYCLE, RED_UP_CYCLE);
}

static void runUntilShown(SpruceServerRun& run, const ScreenText& screen, const std::string& label, const std::string& value, int capCycle) {
  while (run.cycle() < capCycle && !screen.showsField(label, value)) {
    run.runUntil(std::min(run.cycle() + POLL_CYCLES, capCycle));
  }
}

TEST_CASE("OrbitTest on spruce-server-1/-2, test 0: \"orbittest\" typed at the Executive from microcycle 80000000 and test number 0 from 100000000, the mouse moved by (125, -73) onto 'Single step' at 105000000 and clicked with RED from 115000000 to 116000000, the screen reads in Gacha10, by 128700000 (ContrAlto 2's 117000000 and 10 %), Passes 1, Errors 0, INCON 0, Behind 0, stableROS 1, badROS 0 and IACS 0 (OrbitTest doc, test 0; ContrAlto 2 oracle screen at 140000000); written to build/InterimTests/orbittest-0.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int        capCycle = 128700000;
  const ALFont     gacha10  = ALFontFile::read(AltoFonts::gacha10());
  SpruceServerRun  run(capCycle);
  const ScreenText screen(run.frameBuffer(), gacha10);
  stepTest0(run);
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

static void bugField(SpruceServerRun& run, int cycle, int dx, int dy, const std::vector<AltoKey>& keys) {
  const int clickCycles = 1000000;
  const int typeCycles  = 3000000;
  run.runUntil(cycle);
  run.moveMouse(dx, dy);
  clickRed(run, cycle + 2 * clickCycles, cycle + 3 * clickCycles);
  run.typeAt(cycle + 3 * clickCycles + typeCycles - clickCycles, keys);
}

static void play(SpruceServerRun& run, const OrbitTestBlock& block) {
  const int toTestNumber    = -200;
  const int toParameterSet  = 12;
  const int fieldCycles     = 10000000;
  const int singleStepCycle = block.startCycle + 25000000;
  const int secondStepCycle = block.startCycle + 50000000;
  const int clickCycles     = 1000000;
  bugField(run, block.startCycle, toTestNumber, 0, block.test);
  if (block.parameterSet.empty()) {
    run.runUntil(block.startCycle + fieldCycles);
    run.moveMouse(-toTestNumber, 0);
  } else {
    bugField(run, block.startCycle + fieldCycles, 0, toParameterSet, block.parameterSet);
    run.runUntil(block.startCycle + 2 * fieldCycles);
    run.moveMouse(-toTestNumber, -toParameterSet);
  }
  clickRed(run, singleStepCycle, singleStepCycle + clickCycles);
  if (block.secondStep) {
    clickRed(run, secondStepCycle, secondStepCycle + clickCycles);
  }
  run.runUntil(block.startCycle + BLOCK_CYCLES);
}

TEST_CASE("OrbitTest on spruce-server-1/-2, after test 0 as above, in blocks of 80000000 microcycles from 140000000 that bug 'Test number' and 'Parameter set' to type them and then 'Single step' (twice for test 12), shows by the end of each block, in Gacha10, the results ContrAlto 2 shows: tests 4/1 and 4/2 read 10000B and 200B words with BEHIND, 9/1 and 9/2 read back DBC and width with IACS, 10 clears DeltaWC, 12/1 to 12/6 count DWC 47B, 20B, 16B, 20B, 200B and 47B, all with Errors 0; and test 1, last, sees REFRESH every 2 ms: Passes 1, Errors 0, a refresh time of 1518 microseconds, within the 1000 to 3000 that test-design.md allows for OrbitTest's rough estimate of 2 ms, and no 'Refresh timeout', where ContrAlto 2 times out (OrbitTest doc; Orbit guide 1.9; oracle screens 220000000 to 1020000000); written to build/InterimTests/orbittest-N.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const std::vector<OrbitTestBlock> blocks = {
    { 140000000, { AltoKey::DIGIT_4, AltoKey::RETURN }, { AltoKey::DIGIT_1, AltoKey::RETURN }, false, { { "Passes", "1." }, { "Errors", "0." }, { "Behind", "1b" }, { "Words read", "10000b" } } },
    { 220000000, { AltoKey::DIGIT_4, AltoKey::RETURN }, { AltoKey::DIGIT_2, AltoKey::RETURN }, false, { { "Passes", "1." }, { "Errors", "0." }, { "Behind", "1b" }, { "Words read", "200b" } } },
    { 300000000, { AltoKey::DIGIT_9, AltoKey::RETURN }, { AltoKey::DIGIT_1, AltoKey::RETURN }, false, { { "Passes", "1." }, { "Errors", "0." }, { "IACS", "1b" } } },
    { 380000000, { AltoKey::DIGIT_9, AltoKey::RETURN }, { AltoKey::DIGIT_2, AltoKey::RETURN }, false, { { "Passes", "1." }, { "Errors", "0." }, { "IACS", "1b" } } },
    { 460000000, { AltoKey::DIGIT_1, AltoKey::DIGIT_0, AltoKey::RETURN }, {}, false, { { "Passes", "1." }, { "Errors", "0." }, { "DWC", "0b" } } },
    { 540000000, { AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::RETURN }, { AltoKey::DIGIT_1, AltoKey::RETURN }, true, { { "Passes", "2." }, { "Errors", "0." }, { "DWC", "47b" }, { "Width", "7777b" } } },
    { 620000000, { AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::RETURN }, { AltoKey::DIGIT_2, AltoKey::RETURN }, true, { { "Errors", "0." }, { "DWC", "20b" } } },
    { 700000000, { AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::RETURN }, { AltoKey::DIGIT_3, AltoKey::RETURN }, true, { { "Errors", "0." }, { "DWC", "16b" }, { "DBC", "1b" }, { "Width", "0b" } } },
    { 780000000, { AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::RETURN }, { AltoKey::DIGIT_4, AltoKey::RETURN }, true, { { "Errors", "0." }, { "DWC", "20b" } } },
    { 860000000, { AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::RETURN }, { AltoKey::DIGIT_5, AltoKey::RETURN }, true, { { "Errors", "0." }, { "DWC", "200b" } } },
    { 940000000, { AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::RETURN }, { AltoKey::DIGIT_6, AltoKey::RETURN }, true, { { "Errors", "0." }, { "DWC", "47b" } } },
    { 1020000000, { AltoKey::DIGIT_1, AltoKey::RETURN }, {}, false, { { "Passes", "1." }, { "Errors", "0." } } },
  };
  const ALFont     gacha10 = ALFontFile::read(AltoFonts::gacha10());
  SpruceServerRun  run(blocks.back().startCycle + BLOCK_CYCLES);
  const ScreenText screen(run.frameBuffer(), gacha10);
  stepTest0(run);
  for (const OrbitTestBlock& block : blocks) {
    play(run, block);
    const std::string png = run.writeScreen("orbittest-" + std::to_string(block.startCycle / 1000000) + ".png");
    MESSAGE("OrbitTest's block from " << block.startCycle << " is in " << png);
    for (const OrbitTestField& field : block.fields) {
      CHECK_MESSAGE(screen.showsField(field.label, field.value), field.label << " " << field.value);
    }
  }
  CHECK_FALSE(screen.shows("Refresh timeout"));
  CHECK(screen.showsField("Refresh time", "1518."));
}

TEST_CASE("OrbitTest on spruce-server-1/-2 with the adapter cable jumpered, after test 0 as above, test 3 bugged and single-stepped in the block from 140000000 checks the adapter command and status logic on 1000 random commands and shows by the block's end, in Gacha10, Passes 1, Errors 0 and ROS Status 02 to 11 0: the jumper loops each command back as status word 0, its complement as word 1 and every other status word 0, as test 3 expects (OrbitTest doc, test 3 and \"Adapter cable\"; Orbit guide 1.5); written to build/InterimTests/orbittest-jumpered-3.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const OrbitTestBlock block   = { 140000000, { AltoKey::DIGIT_3, AltoKey::RETURN }, {}, false, { { "Passes", "1." }, { "Errors", "0." }, { "ROS Status 02", "0b" }, { "ROS Status 03", "0b" }, { "ROS Status 04", "0b" }, { "ROS Status 05", "0b" }, { "ROS Status 06", "0b" },
                                                                                                          { "ROS Status 07", "0b" }, { "ROS Status 08", "0b" }, { "ROS Status 09", "0b" }, { "ROS Status 10", "0b" }, { "ROS Status 11", "0b" } } };
  const ALFont         gacha10 = ALFontFile::read(AltoFonts::gacha10());
  SpruceServerRun      run(block.startCycle + BLOCK_CYCLES);
  const ScreenText     screen(run.frameBuffer(), gacha10);
  run.jumperROSCable();
  stepTest0(run);
  play(run, block);
  const std::string png = run.writeScreen("orbittest-jumpered-3.png");
  MESSAGE("OrbitTest's test 3 is in " << png);
  for (const OrbitTestField& field : block.fields) {
    CHECK_MESSAGE(screen.showsField(field.label, field.value), field.label << " " << field.value);
  }
}

TEST_SUITE_END();
