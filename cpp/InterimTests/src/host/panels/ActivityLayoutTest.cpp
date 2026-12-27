#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/ActivityLayout.hpp"


static const double WIDTH   = 377;
static const int    GROUPS  = 6;
static const int    DRIVES  = 2;
static const int    DETAILS = 9;

static const ActivityLayout FOLDED(WIDTH, GROUPS, DRIVES, DETAILS, false);
static const ActivityLayout OPEN(WIDTH, GROUPS, DRIVES, DETAILS, true);

TEST_CASE("ActivityLayout gives each group of tasks a row with its name, its bar and its share") {
  CHECK(FOLDED.groupNameFrame(0) == PageRect(14, 12, 100, 22));
  CHECK(FOLDED.barFrame(0) == PageRect(124, 18.5, 195, 9));
  CHECK(FOLDED.percentFrame(0) == PageRect(329, 12, 34, 22));
  CHECK(FOLDED.groupNameFrame(5) == PageRect(14, 122, 100, 22));
}

TEST_CASE("ActivityLayout fills the bar of a group up to its share") {
  CHECK(FOLDED.filledBarFrame(0, 40) == PageRect(124, 18.5, 78, 9));
  CHECK(FOLDED.filledBarFrame(0, 0).width() == 0);
}

TEST_CASE("ActivityLayout puts under the bars a row for each drive, with its lamps and the place of its heads, and one for the Ethernet") {
  CHECK(FOLDED.driveNameFrame(0) == PageRect(14, 150, 64, 30));
  CHECK(FOLDED.lampFrame(0, 0) == PageRect(78, 154, 44, 22));
  CHECK(FOLDED.lampFrame(1, 2) == PageRect(178, 184, 44, 22));
  CHECK(FOLDED.placeFrame(0, 3) == PageRect(234, 150, 129, 30));
  CHECK(FOLDED.etherNameFrame() == PageRect(14, 210, 64, 30));
  CHECK(FOLDED.etherFrame() == PageRect(78, 210, 285, 30));
}

TEST_CASE("ActivityLayout ends with the button of the details, folded") {
  CHECK(FOLDED.detailsButtonFrame() == PageRect(14, 240, 349, 40));
  CHECK(FOLDED.height() == 286);
}

TEST_CASE("ActivityLayout with the details open shows them in two columns, and the note under them") {
  CHECK(OPEN.detailFrame(0) == PageRect(14, 284, 162.5, 18));
  CHECK(OPEN.detailFrame(1) == PageRect(200.5, 284, 162.5, 18));
  CHECK(OPEN.detailFrame(8) == PageRect(14, 380, 162.5, 18));
  CHECK(OPEN.noteFrame() == PageRect(14, 408, 349, 32));
  CHECK(OPEN.height() == 446);
}

TEST_CASE("ActivityLayout of an Alto that is off is one line") {
  CHECK(ActivityLayout::heightWithNothing() == 46);
}
