#include "doctest.h"

#include "RoomLane.hpp"
#include "fakes/CycledMachineSpy.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/SteppedMachineSpy.hpp"
#include "room/HostTurns.hpp"
#include "room/RoomClock.hpp"

#include <string>
#include <vector>


static const int  NEVER_HALTS   = 1000000;
static const bool OFF_THE_CABLE = false;

TEST_CASE("HostTurns gives a turn to the machines of every lane, each time the host shows a frame, on the host's own thread") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  HostTurns                turns({ RoomLane(0, OFF_THE_CABLE), RoomLane(1, OFF_THE_CABLE) });
  turns.start({ &first, &second }, { &firstCycled, &secondCycled }, &clock);
  CHECK(steps.empty());
  turns.frame();
  CHECK(steps == std::vector<std::string>{ "first", "second" });
  turns.frame();
  CHECK(steps.size() == 4);
}
