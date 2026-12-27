#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PrintTrayLayout.hpp"


static const PrintTrayLayout TRAY(377);

TEST_CASE("PrintTrayLayout gives the sheets a strip as wide as the card, each 110 points tall in its own shape") {
  CHECK(TRAY.sheetsFrame() == PageRect(14, 12, 363, 110));
  CHECK(TRAY.sheetFrame(0, 0.5) == PageRect(0, 0, 55, 110));
  CHECK(TRAY.sheetFrame(2, 0.5) == PageRect(126, 0, 55, 110));
}

TEST_CASE("PrintTrayLayout puts the button that shares them under the sheets, as wide as it asks, and ends under it") {
  CHECK(TRAY.shareFrame(120) == PageRect(14, 130, 120, 44));
  CHECK(PrintTrayLayout::height() == 186);
}
