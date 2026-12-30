#include "doctest.h"

#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "demos/WebRooms.hpp"
#include "fakes/RunClockFake.hpp"
#include "running/ConsoleRun.hpp"
#include "session/NoEthernetCable.hpp"

#include <sstream>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_SPRUCE_SERVER = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("spruce-server-1.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-2.dsk");
static const int         PRINT_SERVER          = 1;
static const long long   EXECUTIVE_CYCLE       = 80000000;
static const long long   PRINTED_CYCLE         = 245000000;
static const std::string BOTH_SHEETS           = "printed sheet 1\nprinted sheet 2\n";

static void runUntil(InterimSession* session, long long cycle) {
  while (session->cycles() < cycle) {
    session->cycle();
  }
}

TEST_CASE("ConsoleRun says a line for each sheet the Dover prints and keeps none: Spruce print align.press on the web's network-print room's print server prints the alignment cross and Spruce's break page" * doctest::skip(WITHOUT_SPRUCE_SERVER)) {
  std::ostringstream out;
  NoEthernetCable    noCable;
  RunClockFake       clock;
  ConsoleRun         run(WebRooms::room("network-print.json").machine(PRINT_SERVER).run(), InterimResources::folder(), InterimResources::folder() + "/restricted", &noCable, &clock, out);
  runUntil(run.session(), EXECUTIVE_CYCLE);
  run.session()->input()->paste("Spruce print align.press\r");
  runUntil(run.session(), PRINTED_CYCLE);
  CHECK(out.str() == BOTH_SHEETS);
  CHECK(run.session()->printTray().pages() == 0);
}

TEST_CASE("ConsoleRun has no power button to press, so it powers on the Alto of a run that waits for it" * doctest::skip(!AltoIIPROMs::present())) {
  std::ostringstream out;
  NoEthernetCable    noCable;
  RunClockFake       clock;
  ConsoleRun         run(RunJSON::read("waiting.json", "{\"drive0\": null, \"power\": \"button\"}"), InterimResources::folder(), InterimResources::folder() + "/restricted", &noCable, &clock, out);
  CHECK_FALSE(run.session()->isOff());
  run.runFor(1);
  CHECK(run.session()->cycles() > 0);
}

TEST_SUITE_END();
