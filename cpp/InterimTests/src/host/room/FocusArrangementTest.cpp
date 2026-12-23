#include "doctest.h"

#include "host/room/ArrangementPages.hpp"
#include "room/FocusArrangement.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"

#include <vector>


static const AntialiasedScaling  FILL;
static const PixelPerfectScaling WHOLE_PIXELS;

static bool isOver(const PageRect& one, const PageRect& other) {
  const double pixel = 0.51;
  return one.minX() + pixel < other.maxX() && other.minX() + pixel < one.maxX() && one.minY() + pixel < other.maxY() && other.minY() + pixel < one.maxY();
}

static bool isOn(const PageRect& page, const PageRect& rect) {
  const double pixel = 0.51;
  return rect.minX() >= page.minX() - pixel && rect.minY() >= page.minY() - pixel && rect.maxX() <= page.maxX() + pixel && rect.maxY() <= page.maxY() + pixel;
}

static bool hasEveryTitleOnThePageAndOffTheScreens(const ScreenPlacement& placement, const PageRect& page, int machines) {
  for (int titled = 0; titled < machines; titled++) {
    if (!isOn(page, placement.titleOf(titled)) || !isOn(page, placement.frameOf(titled))) {
      return false;
    }
    for (int machine = 0; machine < machines; machine++) {
      if (isOver(placement.titleOf(titled), placement.frameOf(machine)) || (machine != titled && (isOver(placement.titleOf(titled), placement.titleOf(machine)) || isOver(placement.frameOf(titled), placement.frameOf(machine))))) {
        return false;
      }
    }
  }
  return true;
}

TEST_CASE("FocusArrangement shows the focused Alto as large as the page allows and the other in the space left below, at least 100 points tall, its title turned to leave the focused one more height") {
  const ScreenPlacement placement = FocusArrangement(IPAD_PORTRAIT, 2, 1, FILL).placement();
  CHECK(placement.hasTurnedTitle(0));
  CHECK_FALSE(placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 379.50, 1086.00, 75.00, 100.00));
  CHECK(isAt(placement.frameOf(1), 21.00, 22.00, 792.00, 1056.00));
}

TEST_CASE("FocusArrangement shows the focused Alto at the largest whole scale, the others larger in the space that leaves") {
  const ScreenPlacement placement = FocusArrangement(IPAD_PORTRAIT, 3, 1, WHOLE_PIXELS).placement();
  CHECK(!placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 104.00, 838.00, 261.00, 348.00));
  CHECK(isAt(placement.frameOf(1), 114.00, 22.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 469.00, 838.00, 261.00, 348.00));
}

TEST_CASE("FocusArrangement shows the others at the right when that leaves the focused one larger, in two rows") {
  const ScreenPlacement placement = FocusArrangement(IPAD_LANDSCAPE, 3, 1, FILL).placement();
  CHECK(placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 796.00, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(1), 95.00, 13.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 796.00, 421.33, 303.00, 404.00));
}

TEST_CASE("FocusArrangement turns the title of the focused Alto, which shows it larger, and not those of the others, which are larger with their titles above") {
  const ScreenPlacement placement = FocusArrangement(IPAD_LANDSCAPE, 4, 0, FILL).placement();
  CHECK(placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 22.00, 13.00, 606.00, 808.00));
  for (int machine = 1; machine < 4; machine++) {
    CHECK_FALSE(placement.hasTurnedTitle(machine));
  }
  CHECK(isAt(placement.frameOf(1), 636.00, 37.00, 271.00, 361.33));
  CHECK(isAt(placement.frameOf(2), 915.00, 37.00, 271.00, 361.33));
  CHECK(isAt(placement.frameOf(3), 775.50, 435.50, 271.00, 361.33));
}

TEST_CASE("FocusArrangement keeps every title on the page and off the screens, wherever the title of the focused Alto and those of the others go") {
  const std::vector<const ScreenScaling*> scalings = { &FILL, &WHOLE_PIXELS };
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPAD_PORTRAIT, WEB_RETINA, IPHONE_LANDSCAPE, IPHONE_PORTRAIT }) {
    for (int machines = 2; machines <= 9; machines++) {
      for (const ScreenScaling* scaling : scalings) {
        const ScreenPlacement placement = FocusArrangement(page, machines, 0, *scaling).placement();
        CAPTURE(machines);
        CAPTURE(page.rect().width());
        CHECK(hasEveryTitleOnThePageAndOffTheScreens(placement, page.rect(), machines));
      }
    }
  }
}

TEST_CASE("FocusArrangement shows four others at the right in two rows of two") {
  const ScreenPlacement placement = FocusArrangement(IPAD_LANDSCAPE, 5, 1, FILL).placement();
  CHECK(placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 636.00, 37.00, 271.00, 361.33));
  CHECK(isAt(placement.frameOf(1), 22.00, 13.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 915.00, 37.00, 271.00, 361.33));
  CHECK(isAt(placement.frameOf(3), 636.00, 435.50, 271.00, 361.33));
  CHECK(isAt(placement.frameOf(4), 915.00, 435.50, 271.00, 361.33));
}

TEST_CASE("FocusArrangement shows the others at the right of a tall page when they are larger there") {
  const ScreenPlacement placement = FocusArrangement(IPAD_PORTRAIT, 5, 1, WHOLE_PIXELS).placement();
  CHECK(!placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 622.50, 22.00, 203.25, 271.00));
  CHECK(isAt(placement.frameOf(1), 8.25, 193.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 622.50, 315.00, 203.25, 271.00));
  CHECK(isAt(placement.frameOf(3), 622.50, 608.00, 203.25, 271.00));
  CHECK(isAt(placement.frameOf(4), 622.50, 901.00, 203.25, 271.00));
}

TEST_CASE("FocusArrangement shows the only Alto of a room in the middle") {
  const ScreenPlacement placement = FocusArrangement(WEB_RETINA, 1, 0, FILL).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 227.00, 70.00, 606.00, 808.00));
}

TEST_CASE("FocusArrangement shows the others in rows of two and two below on a phone") {
  const ScreenPlacement placement = FocusArrangement(IPHONE_PORTRAIT, 5, 1, WHOLE_PIXELS).placement();
  CHECK(!placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 22.00, 361.00, 163.50, 218.00));
  CHECK(isAt(placement.frameOf(1), 95.50, 81.00, 202.00, 269.33));
  CHECK(isAt(placement.frameOf(2), 207.67, 361.00, 163.50, 218.00));
  CHECK(isAt(placement.frameOf(3), 22.00, 589.33, 163.50, 218.00));
  CHECK(isAt(placement.frameOf(4), 207.67, 589.33, 163.50, 218.00));
}

TEST_CASE("FocusArrangement shows the others in a row below on a phone") {
  const ScreenPlacement placement = FocusArrangement(IPHONE_PORTRAIT, 5, 1, FILL).placement();
  CHECK(!placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 8.00, 654.11, 88.25, 117.67));
  CHECK(isAt(placement.frameOf(1), 8.00, 105.22, 377.00, 502.67));
  CHECK(isAt(placement.frameOf(2), 104.25, 654.11, 88.25, 117.67));
  CHECK(isAt(placement.frameOf(3), 200.50, 654.11, 88.25, 117.67));
  CHECK(isAt(placement.frameOf(4), 296.75, 654.11, 88.25, 117.67));
}

TEST_CASE("FocusArrangement shows the others beside the focused on a low phone page") {
  const ScreenPlacement placement = FocusArrangement(IPHONE_LANDSCAPE, 3, 1, FILL).placement();
  CHECK(placement.hasTurnedTitle(1));
  CHECK(isAt(placement.frameOf(0), 361.67, 51.33, 202.00, 269.33));
  CHECK(isAt(placement.frameOf(1), 81.00, 8.00, 267.00, 356.00));
  CHECK(isAt(placement.frameOf(2), 577.33, 51.33, 202.00, 269.33));
}

TEST_CASE("FocusArrangement still shows every Alto of a room of forty inside the page, none over another") {
  const ScreenPlacement placement = FocusArrangement(IPAD_LANDSCAPE, 40, 0, FILL).placement();
  for (int machine = 0; machine < 40; machine++) {
    const PageRect frame = placement.frameOf(machine);
    CHECK(frame.width() > 0);
    CHECK(frame.minX() >= 0);
    CHECK(frame.minY() >= 0);
    CHECK(frame.maxX() <= 1194);
    CHECK(frame.maxY() <= 834);
    CHECK(placement.machineAt(PagePoint(frame.midX(), frame.midY())) == machine);
  }
}

TEST_CASE("FocusArrangement leaves out the others on a page too small for its gaps") {
  const ScreenPlacement placement = FocusArrangement(AltoPage(PageRect(0, 0, 10, 10), ALTO, 1), 2, 0, FILL).placement();
  CHECK(placement.frameOf(0).width() == 0);
  CHECK_FALSE(placement.shows(1));
}
