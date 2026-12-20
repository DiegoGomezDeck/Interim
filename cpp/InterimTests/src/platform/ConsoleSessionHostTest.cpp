#include "doctest.h"

#include "running/ConsoleSessionHost.hpp"

#include <sstream>


TEST_CASE("ConsoleSessionHost writes where and why the Alto halted, as a line") {
  std::ostringstream out;
  ConsoleSessionHost host(out);
  host.showHalt("undefined ALUF 16", 1234);
  CHECK(out.str() == "halted at cycle 1234: undefined ALUF 16\n");
}

TEST_CASE("ConsoleSessionHost tells the time since it was made, which never goes back") {
  std::ostringstream out;
  ConsoleSessionHost host(out);
  const double       first = host.nowMillis();
  CHECK(first >= 0);
  CHECK(host.nowMillis() >= first);
}
