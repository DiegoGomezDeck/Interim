#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PartTitleLayout.hpp"


static const PartTitleLayout TITLE(377);

TEST_CASE("PartTitleLayout starts the title of a part with its icon and its name, and ends it with its chevron") {
  CHECK(TITLE.iconFrame() == PageRect(14, 12, 20, 20));
  CHECK(TITLE.nameFrame(100) == PageRect(44, 0, 100, 44));
  CHECK(TITLE.chevronFrame() == PageRect(347, 14, 16, 16));
}

TEST_CASE("PartTitleLayout gives the detail of a part what its name leaves up to the chevron") {
  CHECK(TITLE.detailFrame(100) == PageRect(154, 0, 183, 44));
}

TEST_CASE("PartTitleLayout cuts a name too long before the chevron, with no detail") {
  CHECK(TITLE.nameFrame(500) == PageRect(44, 0, 293, 44));
  CHECK(TITLE.detailFrame(500).width() == 0);
}
