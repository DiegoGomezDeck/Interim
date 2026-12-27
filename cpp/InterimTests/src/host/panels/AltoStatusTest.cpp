#include "doctest.h"

#include "panels/AltoStatus.hpp"
#include "session/Speed.hpp"


static const Speed IN_REAL_TIME(5870000, 1000, 60, 600);
static const Speed BELOW_REAL_TIME(2935000, 1000, 60, 600);

TEST_CASE("AltoStatus starts running, with no warning") {
  const AltoStatus status;
  CHECK(status.text() == "Running");
  CHECK_FALSE(status.isWarning());
}

TEST_CASE("AltoStatus tells the speed of the Alto, and warns while it is below real time") {
  AltoStatus status;
  status.showSpeed(BELOW_REAL_TIME);
  CHECK(status.text() == "2.9 Mcycles/s · 0.50× real time · 10.0 ms/frame");
  CHECK(status.isWarning());
  status.showSpeed(IN_REAL_TIME);
  CHECK(status.text() == "5.9 Mcycles/s · 1.00× real time · 10.0 ms/frame");
  CHECK_FALSE(status.isWarning());
}

TEST_CASE("AltoStatus tells in a word whether the Alto runs, is off or halted") {
  AltoStatus status;
  status.showSpeed(IN_REAL_TIME);
  CHECK(status.state() == "Running");
  status.showHalt("the microcode jumped to 0", 1234);
  CHECK(status.state() == "Halted");
  status.showPower(false);
  CHECK(status.state() == "Off");
}

TEST_CASE("AltoStatus warns where the Alto halted, and keeps it when its speed comes after") {
  AltoStatus status;
  status.showHalt("the microcode jumped to 0", 1234);
  status.showSpeed(IN_REAL_TIME);
  CHECK(status.text() == "Halted at cycle 1234: the microcode jumped to 0");
  CHECK(status.isWarning());
}

TEST_CASE("AltoStatus says that the Alto is off, with no warning, though it had halted") {
  AltoStatus status;
  status.showHalt("the microcode jumped to 0", 1234);
  status.showPower(false);
  CHECK(status.text() == "Off");
  CHECK_FALSE(status.isWarning());
}

TEST_CASE("AltoStatus of an Alto powered on again starts running, and tells its speed though it had halted before") {
  AltoStatus status;
  status.showHalt("the microcode jumped to 0", 1234);
  status.showPower(false);
  status.showPower(true);
  CHECK(status.text() == "Running");
  status.showSpeed(IN_REAL_TIME);
  CHECK(status.text() == "5.9 Mcycles/s · 1.00× real time · 10.0 ms/frame");
}
