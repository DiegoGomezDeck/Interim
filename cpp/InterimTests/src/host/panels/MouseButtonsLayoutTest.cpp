#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/MouseButtonsLayout.hpp"


static const PageRect AREA(0, 0, 688, 52);

TEST_CASE("MouseButtonsLayout puts RED, YELLOW and BLUE side by side from left to right, as on the Alto's mouse, as tall as the area, with the gaps of the keyboard's keys") {
  const MouseButtonsLayout layout(AREA);
  CHECK(layout.frameOf(MouseButton::RED) == PageRect(4, 4, 224, 44));
  CHECK(layout.frameOf(MouseButton::YELLOW) == PageRect(232, 4, 224, 44));
  CHECK(layout.frameOf(MouseButton::BLUE) == PageRect(460, 4, 224, 44));
}

TEST_CASE("MouseButtonsLayout places the buttons from the corner of its area") {
  const MouseButtonsLayout layout(PageRect(100, 300, 688, 52));
  CHECK(layout.frameOf(MouseButton::RED) == PageRect(104, 304, 224, 44));
}

TEST_CASE("MouseButtonsLayout finds the button under a point") {
  const MouseButtonsLayout layout(AREA);
  CHECK(layout.buttonAt(PagePoint(10, 26)) == MouseButton::RED);
  CHECK(layout.buttonAt(PagePoint(344, 6)) == MouseButton::YELLOW);
  CHECK(layout.buttonAt(PagePoint(680, 46)) == MouseButton::BLUE);
}

TEST_CASE("MouseButtonsLayout finds no button between the buttons or around them") {
  const MouseButtonsLayout layout(AREA);
  CHECK_FALSE(layout.buttonAt(PagePoint(230, 26)).has_value());
  CHECK_FALSE(layout.buttonAt(PagePoint(2, 26)).has_value());
  CHECK_FALSE(layout.buttonAt(PagePoint(344, 50)).has_value());
}
