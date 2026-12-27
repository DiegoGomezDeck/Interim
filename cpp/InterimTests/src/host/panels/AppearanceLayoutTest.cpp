#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AppearanceLayout.hpp"


static const AppearanceLayout IPAD(391);
static const AppearanceLayout IPHONE(325);

TEST_CASE("AppearanceLayout gives the title bars a row") {
  CHECK(IPAD.titleBarsFrame() == PageRect(14, 0, 363, 48));
}

TEST_CASE("AppearanceLayout puts the swatches of each look beside its name where both fit") {
  CHECK(IPAD.lookFrame(0) == PageRect(0, 48, 391, 53));
  CHECK(IPAD.lookFrame(1) == PageRect(0, 101, 391, 53));
  CHECK(IPAD.lookNameFrame() == PageRect(14, 10.5, 88, 33));
  CHECK(IPAD.swatchFrame(0, 6) == PageRect(110, 5, 273.0 / 6, 44));
  CHECK(IPAD.swatchFrame(5, 6).maxX() == doctest::Approx(383));
  CHECK(IPAD.height() == 154);
}

TEST_CASE("AppearanceLayout puts the swatches under the name on an iPhone, a finger wide each") {
  CHECK(IPHONE.lookNameFrame() == PageRect(14, 5, 303, 33));
  CHECK(IPHONE.swatchFrame(0, 6) == PageRect(14, 38, 50.5, 44));
  CHECK(IPHONE.lookFrame(1) == PageRect(0, 134, 325, 86));
  CHECK(IPHONE.height() == 220);
}
