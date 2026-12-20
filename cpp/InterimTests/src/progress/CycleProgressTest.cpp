#include "doctest.h"

#include "fakes/ClockFake.hpp"
#include "fakes/OutputStreamSpy.hpp"
#include "progress/CycleProgress.hpp"


static const int MILLION = 1000000;

static void cycle(CycleProgress& progress, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    progress.cycled();
  }
}

TEST_CASE("CycleProgress tells, every so many million microcycles, how many of the run's microcycles are done") {
  OutputStreamSpy out;
  ClockFake       clock;
  CycleProgress   progress(out, clock, 3 * MILLION, MILLION);
  clock.advance(0.17);
  cycle(progress, MILLION - 1);
  CHECK(out.str() == "");
  cycle(progress, 2 * MILLION + 1);
  CHECK(out.str().rfind("  1M/3M cycles", 0) == 0);
  CHECK(out.str().find("  2M/3M cycles") != std::string::npos);
  CHECK(out.str().find("  3M/3M cycles") != std::string::npos);
}

TEST_CASE("CycleProgress tells, with each report, how fast the run has gone since it started, against a real Alto") {
  OutputStreamSpy out;
  ClockFake       clock;
  CycleProgress   progress(out, clock, 3 * MILLION, MILLION);
  clock.advance(0.17);
  cycle(progress, MILLION);
  clock.advance(0.33);
  cycle(progress, MILLION);
  CHECK(out.str() == "  1M/3M cycles · 5.9 Mcycles/s · 1.00× real time\n"
                     "  2M/3M cycles · 4.0 Mcycles/s · 0.68× real time\n");
}

TEST_CASE("CycleProgress times the run from when it is made") {
  OutputStreamSpy out;
  ClockFake       clock;
  clock.advance(100.0);
  CycleProgress   progress(out, clock, MILLION, MILLION);
  clock.advance(0.17);
  cycle(progress, MILLION);
  CHECK(out.str() == "  1M/1M cycles · 5.9 Mcycles/s · 1.00× real time\n");
}

TEST_CASE("CycleProgress flushes each report, so it shows through a pipe while the run goes on") {
  OutputStreamSpy out;
  ClockFake       clock;
  CycleProgress   progress(out, clock, 2 * MILLION, MILLION);
  clock.advance(1.0);
  cycle(progress, MILLION);
  CHECK(out.flushes() == 1);
}

TEST_CASE("CycleProgress counts a run of more microcycles than an int holds, as a Trident pack certified with TFU takes billions") {
  OutputStreamSpy out;
  ClockFake       clock;
  CycleProgress   progress(out, clock, 3000LL * MILLION, 1);
  clock.advance(0.17);
  progress.cycled();
  CHECK(out.str().rfind("  0M/3000M cycles", 0) == 0);
}
