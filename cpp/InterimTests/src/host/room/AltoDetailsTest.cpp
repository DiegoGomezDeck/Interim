#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/AltoDrawing.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"

#include <vector>


static const PageRect BODY(0, 0, 564, 891);
static const double   KEYBOARD_BOTTOM = 525;
static const double   PLATFORM_TOP    = 855;

static std::vector<DrawnBox> wholeAlto(bool hasSecondDrive) {
  return AltoDrawing::of(AltoPortrait::WHOLE, ALTO, hasSecondDrive).boxesIn(BODY);
}

static std::vector<PageRect> slotsOf(const std::vector<DrawnBox>& boxes) {
  std::vector<PageRect> slots;
  for (const DrawnBox& box : boxes) {
    if (box.color() == DrawingColors::INK && box.rect().width() == doctest::Approx(50) && box.rect().minY() > KEYBOARD_BOTTOM) {
      slots.push_back(box.rect());
    }
  }
  return slots;
}

static int countOf(int color, const std::vector<DrawnBox>& boxes) {
  int count = 0;
  for (const DrawnBox& box : boxes) {
    count += box.color() == color ? 1 : 0;
  }
  return count;
}

TEST_CASE("AltoDrawing vents the cabinet with rows of six short slots, fewer rows under a second drive") {
  const std::vector<PageRect> one = slotsOf(wholeAlto(false));
  const std::vector<PageRect> two = slotsOf(wholeAlto(true));
  CHECK(one.size() == 66);
  CHECK(two.size() == 12);
  for (const PageRect& slot : two) {
    CHECK(slot.maxY() < PLATFORM_TOP);
  }
}

TEST_CASE("AltoDrawing stands the cabinet on a platform with two wheels, which reach the ground") {
  const std::vector<DrawnBox> boxes  = wholeAlto(false);
  int                         wheels = 0;
  for (const DrawnBox& box : boxes) {
    if (box.color() == DrawingColors::RIM) {
      CHECK(box.rect().maxY() == doctest::Approx(BODY.maxY()));
      wheels++;
    }
  }
  CHECK(wheels == 2);
}

TEST_CASE("DeviceDrawing gives a Diablo metal sides and bands, a dark window, its white LOAD/RUN switch and four lamps") {
  const DeviceDrawing         diablo = DeviceDrawing::of(DeviceKind::SECOND_DIABLO);
  const std::vector<DrawnBox> boxes  = diablo.boxesIn(PageRect(PagePoint(0, 0), diablo.size()));
  CHECK(countOf(DrawingColors::METAL, boxes) == 5);
  CHECK(countOf(DrawingColors::KEY, boxes) == 1);
  CHECK(countOf(DrawingColors::WHITE, boxes) == 1);
  CHECK(countOf(DrawingColors::YELLOW, boxes) == 1);
  CHECK(countOf(DrawingColors::RED, boxes) == 3);
  CHECK(boxes.front().color() == DrawingColors::CHARCOAL);
}

TEST_CASE("AltoDrawing puts in the cabinet the same Diablo as in the rack, one for each drive") {
  const size_t one = wholeAlto(false).size() - slotsOf(wholeAlto(false)).size();
  const size_t two = wholeAlto(true).size() - slotsOf(wholeAlto(true)).size();
  CHECK(two - one == DeviceDrawing::of(DeviceKind::SECOND_DIABLO).boxesIn(BODY).size());
}
