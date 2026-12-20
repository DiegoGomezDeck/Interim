#include "doctest.h"

#include "acceptance/HashedSheets.hpp"
#include "acceptance/SpruceServerRun.hpp"
#include "input/AltoKey.hpp"

#include <algorithm>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_SPRUCE_SERVER = !SpruceServerRun::present();
static const int  EXECUTIVE_CYCLE       = 80000000;
static const int  POLL_CYCLES           = 1000000;
static const int  PAGE_CYCLE            = 5883500;
static const int  CONTRALTO_ROWS_LATER  = 4;

static void runUntilPrinted(SpruceServerRun& run, const HashedSheets& sheets, int count, int capCycle) {
  while (run.cycle() < capCycle && sheets.count() < count) {
    run.runUntil(std::min(run.cycle() + POLL_CYCLES, capCycle));
  }
}

TEST_CASE("Spruce print align.press on spruce-server-1/-2, typed at the Executive from microcycle 80000000, prints by 230000000 (ContrAlto 2's 209191958 and 10 %) 2 sheets, the alignment cross and Spruce's break page, one page cycle (5883500 microcycles) apart, whose rasters hash as ContrAlto 2's, sha256 ea9c43a7... and cd0a2d86..., 4 scan-lines later: ContrAlto 2 numbers its rows from CS-5 and reads the Orbit with SendVideo off too, where the PrintedPage numbers them from SendVideo, as the adapter processes the Orbit's raster only then (Orbit guide 2.1; oracle ref-unpatched/spruce-align)" * doctest::skip(WITHOUT_SPRUCE_SERVER)) {
  const int       capCycle = 230000000;
  SpruceServerRun run(capCycle);
  HashedSheets    sheets(run.clock(), CONTRALTO_ROWS_LATER);
  run.connectPageSink(&sheets);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::U, AltoKey::C, AltoKey::E, AltoKey::SPACE, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::N, AltoKey::T, AltoKey::SPACE,
                                AltoKey::A, AltoKey::L, AltoKey::I, AltoKey::G, AltoKey::N, AltoKey::PERIOD, AltoKey::P, AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::S, AltoKey::RETURN });
  runUntilPrinted(run, sheets, 2, capCycle);
  MESSAGE("Spruce printed " << sheets.count() << " sheets by microcycle " << run.cycle());
  REQUIRE(sheets.count() == 2);
  CHECK(sheets.sha256(0) == "ea9c43a7f46c8192ade270b51a6006dc2060588961e2a42da11785bf691a4be2");
  CHECK(sheets.sha256(1) == "cd0a2d8602cba762c3067959c4d1b5e847792dd987037dd46d479c24b578fb04");
  CHECK(sheets.cycle(1) - sheets.cycle(0) == PAGE_CYCLE);
}

TEST_SUITE_END();
