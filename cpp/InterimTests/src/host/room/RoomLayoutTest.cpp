#include "doctest.h"

#include "room/FocusLayout.hpp"
#include "room/OverviewLayout.hpp"
#include "room/RoomLayout.hpp"


static const PageSize ALTO(606, 808);
static const double   GAP      = 8;
static const int      MACHINES = 5;
static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);

static std::optional<int> machineAtCentreOf(const RoomLayout& layout, int machine) {
  const PageRect frame = layout.frameOf(machine);
  return layout.machineAt(PagePoint(frame.midX(), frame.midY()));
}

TEST_CASE("RoomLayout gives a host the frame of each Alto of a room and the Alto a tap on it is on, in the overview and the focus view alike") {
  const OverviewLayout overview(IPAD_11_LANDSCAPE, MACHINES, ALTO, GAP);
  const FocusLayout    focus(IPAD_11_LANDSCAPE, MACHINES, 2, ALTO, GAP);
  for (int machine = 0; machine < MACHINES; machine++) {
    CHECK(machineAtCentreOf(overview, machine) == machine);
    CHECK(machineAtCentreOf(focus, machine) == machine);
  }
}
