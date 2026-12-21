#include "doctest.h"

#include "acceptance/HashedSheets.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/SpruceServerRun.hpp"
#include "input/AltoKey.hpp"
#include "snapshot/SnapshotCopy.hpp"

#include <algorithm>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_SPRUCE_SERVER = !SpruceServerRun::present();
static const bool LONG_SKIPPED          = WITHOUT_SPRUCE_SERVER || !LongAcceptanceTests::requested();
static const int  EXECUTIVE_CYCLE       = 80000000;
static const int  POLL_CYCLES           = 1000000;
static const int  PAGE_CYCLE            = 5883500;
static const int  CONTRALTO_ROWS_LATER  = 4;

static void runUntilPrinted(SpruceServerRun& run, const HashedSheets& sheets, int count, int capCycle) {
  while (run.cycle() < capCycle && sheets.count() < count) {
    run.runUntil(std::min(run.cycle() + POLL_CYCLES, capCycle));
  }
}

static std::vector<AltoKey> sprucePrintAlign() {
  return { AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::U, AltoKey::C, AltoKey::E, AltoKey::SPACE, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::N, AltoKey::T, AltoKey::SPACE,
           AltoKey::A, AltoKey::L, AltoKey::I, AltoKey::G, AltoKey::N, AltoKey::PERIOD, AltoKey::P, AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::S, AltoKey::RETURN };
}

TEST_CASE("Spruce print align.press on spruce-server-1/-2, typed at the Executive from microcycle 80000000, prints by 230000000 (ContrAlto 2's 209191958 and 10 %) 2 sheets, the alignment cross and Spruce's break page, one page cycle (5883500 microcycles) apart, whose rasters hash as ContrAlto 2's, sha256 ea9c43a7... and cd0a2d86..., 4 scan-lines later: ContrAlto 2 numbers its rows from CS-5 and reads the Orbit with SendVideo off too, where the PrintedPage numbers them from SendVideo, as the adapter processes the Orbit's raster only then (Orbit guide 2.1; oracle ref-unpatched/spruce-align)" * doctest::skip(WITHOUT_SPRUCE_SERVER)) {
  const int       capCycle = 230000000;
  SpruceServerRun run(capCycle);
  HashedSheets    sheets(run.clock(), CONTRALTO_ROWS_LATER);
  run.connectPageSink(&sheets);
  run.typeAt(EXECUTIVE_CYCLE, sprucePrintAlign());
  runUntilPrinted(run, sheets, 2, capCycle);
  MESSAGE("Spruce printed " << sheets.count() << " sheets by microcycle " << run.cycle());
  REQUIRE(sheets.count() == 2);
  CHECK(sheets.sha256(0) == "ea9c43a7f46c8192ade270b51a6006dc2060588961e2a42da11785bf691a4be2");
  CHECK(sheets.sha256(1) == "cd0a2d8602cba762c3067959c4d1b5e847792dd987037dd46d479c24b578fb04");
  CHECK(sheets.cycle(1) - sheets.cycle(0) == PAGE_CYCLE);
}

TEST_CASE("Spruce print align.press on spruce-server-1/-2, saved to a snapshot at microcycle 213500000, half way through imaging the alignment cross, and restored in another run with copies of its packs, prints the same 2 sheets as the run saved would: the first at microcycle 216288246, the second one page cycle later, whose rasters hash as ContrAlto 2's, sha256 ea9c43a7... and cd0a2d86..., 4 scan-lines later (Orbit guide 2.1, 3.2; oracle ref-unpatched/spruce-align)" * doctest::skip(WITHOUT_SPRUCE_SERVER)) {
  const int       savedCycle = 213500000;
  const int       capCycle   = 230000000;
  const long long firstSheet = 216288246;
  SpruceServerRun saved(savedCycle);
  HashedSheets    savedSheets(saved.clock(), CONTRALTO_ROWS_LATER);
  saved.connectPageSink(&savedSheets);
  saved.typeAt(EXECUTIVE_CYCLE, sprucePrintAlign());
  saved.runUntil(savedCycle);
  REQUIRE(savedSheets.count() == 0);
  SpruceServerRun restored(capCycle);
  HashedSheets    sheets(restored.clock(), CONTRALTO_ROWS_LATER);
  restored.connectPageSink(&sheets);
  saved.copyPacksTo(&restored);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.cycle() == savedCycle);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  runUntilPrinted(restored, sheets, 2, capCycle);
  MESSAGE("Spruce printed " << sheets.count() << " sheets by microcycle " << restored.cycle());
  REQUIRE(sheets.count() == 2);
  CHECK(sheets.sha256(0) == "ea9c43a7f46c8192ade270b51a6006dc2060588961e2a42da11785bf691a4be2");
  CHECK(sheets.sha256(1) == "cd0a2d8602cba762c3067959c4d1b5e847792dd987037dd46d479c24b578fb04");
  CHECK(sheets.cycle(0) == firstSheet);
  CHECK(sheets.cycle(1) - sheets.cycle(0) == PAGE_CYCLE);
}

TEST_CASE("Spruce print altousersprimer.press pages 1 to 2 on spruce-server-1/-2, typed at the Executive from microcycle 80000000, prints by 297500000 (ContrAlto 2's 270426928 and 10 %) 3 sheets in the Dover's face-up order, the Alto User's Primer's contents page, its title page and Spruce's break page, one page cycle apart, whose rasters hash as ContrAlto 2's, sha256 d9232633..., e27f192c... and fb2adc56..., 4 scan-lines later, as for align.press (oracle ref-unpatched/spruce-primer)" * doctest::skip(LONG_SKIPPED)) {
  const int       capCycle = 297500000;
  SpruceServerRun run(capCycle);
  HashedSheets    sheets(run.clock(), CONTRALTO_ROWS_LATER);
  run.connectPageSink(&sheets);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::U, AltoKey::C, AltoKey::E, AltoKey::SPACE, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::N, AltoKey::T, AltoKey::SPACE,
                                AltoKey::A, AltoKey::L, AltoKey::T, AltoKey::O, AltoKey::U, AltoKey::S, AltoKey::E, AltoKey::R, AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::M, AltoKey::E, AltoKey::R,
                                AltoKey::PERIOD, AltoKey::P, AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::S, AltoKey::SPACE, AltoKey::P, AltoKey::A, AltoKey::G, AltoKey::E, AltoKey::S, AltoKey::SPACE,
                                AltoKey::DIGIT_1, AltoKey::SPACE, AltoKey::T, AltoKey::O, AltoKey::SPACE, AltoKey::DIGIT_2, AltoKey::RETURN });
  runUntilPrinted(run, sheets, 3, capCycle);
  MESSAGE("Spruce printed " << sheets.count() << " sheets by microcycle " << run.cycle());
  REQUIRE(sheets.count() == 3);
  CHECK(sheets.sha256(0) == "d923263308d2b801ee3e3fd4f33aa1f46342ec84a93d1e34ca8366993728a3d5");
  CHECK(sheets.sha256(1) == "e27f192ce3feaaeb8ba2e6c4eb3396826b8697da59abacccbd3025f24da159dc");
  CHECK(sheets.sha256(2) == "fb2adc56fc123a8423681acd58c1f948869155947f4bcbe2debe4761467c91b2");
  CHECK(sheets.cycle(1) - sheets.cycle(0) == PAGE_CYCLE);
  CHECK(sheets.cycle(2) - sheets.cycle(1) == PAGE_CYCLE);
}

TEST_SUITE_END();
