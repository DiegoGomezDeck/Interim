#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AppearanceLayout.hpp"


static const AppearanceLayout IPAD(391, false, true);
static const AppearanceLayout IPHONE(325, false, true);

TEST_CASE("AppearanceLayout gives the title bars, the sound of the hardware, its fans and motors and the room button a row each") {
  CHECK(IPAD.titleBarsFrame() == PageRect(14, 0, 363, 48));
  CHECK(IPAD.hardwareSoundFrame() == PageRect(14, 48, 363, 52));
  CHECK(IPAD.fansAndMotorsFrame() == PageRect(14, 100, 363, 52));
  CHECK(IPAD.roomButtonFrame() == PageRect(14, 152, 363, 52));
}

TEST_CASE("AppearanceLayout puts the background and the border last, under a title of their own") {
  CHECK(IPAD.altosFrame() == PageRect(0, 204, 391, 53));
  CHECK(IPAD.backgroundAndBorderFrame() == PageRect(14, 257, 363, 44));
  CHECK(IPAD.backgroundFrame() == PageRect(0, 301, 391, 53));
  CHECK(IPAD.borderFrame() == PageRect(0, 354, 391, 53));
  CHECK(IPAD.height() == 407);
}

TEST_CASE("AppearanceLayout ends at the title of the background and the border while they are folded") {
  CHECK(AppearanceLayout(391, false, false).height() == 301);
  CHECK(AppearanceLayout(325, true, false).height() == 386);
}

TEST_CASE("AppearanceLayout puts the swatches of each look beside its name where both fit") {
  CHECK(IPAD.lookNameFrame() == PageRect(14, 10.5, 88, 33));
  CHECK(IPAD.swatchFrame(0, 6) == PageRect(110, 5, 273.0 / 6, 44));
  CHECK(IPAD.swatchFrame(5, 6).maxX() == doctest::Approx(383));
}

TEST_CASE("AppearanceLayout puts the swatches under the name on an iPhone, a finger wide each") {
  CHECK(IPHONE.lookNameFrame() == PageRect(14, 5, 303, 33));
  CHECK(IPHONE.swatchFrame(0, 6) == PageRect(14, 38, 50.5, 44));
  CHECK(IPHONE.backgroundAndBorderFrame() == PageRect(14, 290, 297, 44));
  CHECK(IPHONE.height() == 506);
}

TEST_CASE("AppearanceLayout gives the choice of the cable and the devices a row under the title bars where it is offered, and moves the rest down") {
  const AppearanceLayout wired(391, true, true);
  CHECK(wired.wiringFrame() == PageRect(14, 48, 363, 52));
  CHECK(wired.hardwareSoundFrame() == PageRect(14, 100, 363, 52));
  CHECK(wired.fansAndMotorsFrame() == PageRect(14, 152, 363, 52));
  CHECK(wired.roomButtonFrame() == PageRect(14, 204, 363, 52));
  CHECK(wired.altosFrame() == PageRect(0, 256, 391, 53));
  CHECK(wired.height() == IPAD.height() + 52);
  CHECK(IPAD.wiringFrame().height() == 0);
}
