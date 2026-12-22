#include "doctest.h"

#include "fakes/MillisClockFake.hpp"
#include "running/ConsoleSessionHost.hpp"

#include <sstream>


TEST_CASE("ConsoleSessionHost writes where and why the Alto halted, as a line") {
  MillisClockFake    clock;
  std::ostringstream out;
  ConsoleSessionHost host(&clock, out);
  host.showHalt("undefined ALUF 16", 1234);
  CHECK(out.str() == "halted at cycle 1234: undefined ALUF 16\n");
}

TEST_CASE("ConsoleSessionHost tells the time of the clock it is given") {
  MillisClockFake    clock;
  std::ostringstream out;
  ConsoleSessionHost host(&clock, out);
  clock.setNowMillis(20);
  CHECK(host.nowMillis() == 20);
}
