#include "doctest.h"

#include "room/DrawingColors.hpp"
#include "splash/PixelArt.hpp"


static void checkBox(const DrawnBox& box, const PageRect& rect, int color) {
  CHECK(box.rect().minX() == rect.minX());
  CHECK(box.rect().minY() == rect.minY());
  CHECK(box.rect().width() == rect.width());
  CHECK(box.rect().height() == rect.height());
  CHECK(box.color() == color);
  CHECK(box.edge() == 0);
}

TEST_CASE("PixelArt draws each run of dots of one color as a box, and nothing where it has a space") {
  const std::vector<DrawnBox> boxes = PixelArt({ "## w", " cdg" }).boxesAt(PagePoint(10, 20), 3);
  REQUIRE(boxes.size() == 5);
  checkBox(boxes[0], PageRect(10, 20, 6, 3), DrawingColors::INK);
  checkBox(boxes[1], PageRect(19, 20, 3, 3), DrawingColors::WHITE);
  checkBox(boxes[2], PageRect(13, 23, 3, 3), DrawingColors::CREAM);
  checkBox(boxes[3], PageRect(16, 23, 3, 3), DrawingColors::CHARCOAL);
  checkBox(boxes[4], PageRect(19, 23, 3, 3), PixelArt::DESKTOP);
}
