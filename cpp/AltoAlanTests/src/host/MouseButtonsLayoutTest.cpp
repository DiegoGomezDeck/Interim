#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "MouseButtonsLayout.hpp"


static const PageRect AREA(0, 0, 176, 1000);

TEST_CASE("MouseButtonsLayout puts RED, YELLOW and BLUE side by side from left to right, as on the Alto's mouse, as tall as the area") {
  const MouseButtonsLayout layout(AREA);
  CHECK(layout.frameOf(MouseButton::RED) == PageRect(8, 8, 48, 984));
  CHECK(layout.frameOf(MouseButton::YELLOW) == PageRect(64, 8, 48, 984));
  CHECK(layout.frameOf(MouseButton::BLUE) == PageRect(120, 8, 48, 984));
}

TEST_CASE("MouseButtonsLayout finds the button under a point") {
  const MouseButtonsLayout layout(AREA);
  CHECK(layout.buttonAt(PagePoint(10, 500)) == MouseButton::RED);
  CHECK(layout.buttonAt(PagePoint(100, 20)) == MouseButton::YELLOW);
  CHECK(layout.buttonAt(PagePoint(160, 980)) == MouseButton::BLUE);
}

TEST_CASE("MouseButtonsLayout finds no button between the buttons or around them") {
  const MouseButtonsLayout layout(AREA);
  CHECK_FALSE(layout.buttonAt(PagePoint(60, 500)).has_value());
  CHECK_FALSE(layout.buttonAt(PagePoint(4, 500)).has_value());
  CHECK_FALSE(layout.buttonAt(PagePoint(100, 996)).has_value());
}
