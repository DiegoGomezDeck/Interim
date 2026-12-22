#include "doctest.h"

#include "room/FocusLayout.hpp"
#include "room/OverviewLayout.hpp"
#include "room/RoomLayout.hpp"


static const PageSize ALTO(606, 808);
static const double   GAP        = 8;
static const double   NO_CAPTION = 0;
static const double   CAPTION    = 20;
static const int      MACHINES   = 5;
static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);

static std::optional<int> machineAtCentreOf(const RoomLayout& layout, int machine) {
  const PageRect frame = layout.frameOf(machine);
  return layout.machineAt(PagePoint(frame.midX(), frame.midY()));
}

TEST_CASE("RoomLayout gives a host the frame of each Alto of a room and the Alto a tap on it is on, in the overview and the focus view alike") {
  const OverviewLayout overview(IPAD_11_LANDSCAPE, MACHINES, ALTO, GAP, NO_CAPTION);
  const FocusLayout    focus(IPAD_11_LANDSCAPE, MACHINES, 2, ALTO, GAP, NO_CAPTION);
  for (int machine = 0; machine < MACHINES; machine++) {
    CHECK(machineAtCentreOf(overview, machine) == machine);
    CHECK(machineAtCentreOf(focus, machine) == machine);
  }
}

static bool isCaptionedRightUnder(const RoomLayout& layout, int machine) {
  const PageRect frame = layout.frameOf(machine);
  return layout.captionOf(machine) == PageRect(frame.minX(), frame.maxY(), frame.width(), CAPTION);
}

TEST_CASE("RoomLayout gives a host the caption of each Alto, right under its screen and as wide, in the overview and the focus view alike, and a tap on it is on that Alto") {
  const OverviewLayout overview(IPAD_11_LANDSCAPE, MACHINES, ALTO, GAP, CAPTION);
  const FocusLayout    focus(IPAD_11_LANDSCAPE, MACHINES, 2, ALTO, GAP, CAPTION);
  for (int machine = 0; machine < MACHINES; machine++) {
    CHECK(isCaptionedRightUnder(overview, machine));
    CHECK(isCaptionedRightUnder(focus, machine));
    CHECK(focus.machineAt(PagePoint(focus.captionOf(machine).midX(), focus.captionOf(machine).midY())) == machine);
    CHECK(focus.captionOf(machine).maxY() <= IPAD_11_LANDSCAPE.maxY());
  }
}
