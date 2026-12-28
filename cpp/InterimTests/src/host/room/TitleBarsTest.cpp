#include "doctest.h"

#include "host/room/ArrangementPages.hpp"
#include "room/AloneArrangement.hpp"
#include "room/FocusArrangement.hpp"
#include "room/OverviewArrangement.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"

#include <algorithm>
#include <cmath>
#include <vector>


static const AntialiasedScaling  FILL;
static const PixelPerfectScaling WHOLE_PIXELS;
static const AltoPage            IPAD_PORTRAIT_OVER_THE_HOME_INDICATOR(PageRect(0, 0, 834, 1174), ALTO, 2);
static const AltoPage            IPAD_PORTRAIT_OVER_THE_KEYBOARD(PageRect(0, 0, 834, 904), ALTO, 2);
static const AltoPage            IPAD_LANDSCAPE_BESIDE_THE_KEYSET(PageRect(290, 0, 904, 834), ALTO, 2);

static const std::vector<AltoPage> PAGES = { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_PORTRAIT_OVER_THE_HOME_INDICATOR, IPAD_PORTRAIT_OVER_THE_KEYBOARD, IPAD_LANDSCAPE_BESIDE_THE_KEYSET, IPAD_MINI_PORTRAIT, WEB_RETINA, IPHONE_LANDSCAPE, IPHONE_PORTRAIT };

static bool isEven(double one, double other) {
  return std::abs(one - other) < 1.01;
}

static PageRect withItsTitle(const ScreenPlacement& placement, int machine) {
  const PageRect frame = placement.frameOf(machine);
  const PageRect title = placement.titleOf(machine);
  const double   left  = std::min(frame.minX(), title.minX());
  const double   top   = std::min(frame.minY(), title.minY());
  return PageRect(left, top, frame.maxX() - left, frame.maxY() - top);
}

static double marginAbove(const ScreenPlacement& placement, const PageRect& page, int machines) {
  double top = page.maxY();
  for (int machine = 0; machine < machines; machine++) {
    top = std::min(top, withItsTitle(placement, machine).minY());
  }
  return top - page.minY();
}

static double marginBelow(const ScreenPlacement& placement, const PageRect& page, int machines) {
  double bottom = page.minY();
  for (int machine = 0; machine < machines; machine++) {
    bottom = std::max(bottom, placement.frameOf(machine).maxY());
  }
  return page.maxY() - bottom;
}

static double marginAtTheLeft(const ScreenPlacement& placement, const PageRect& page, int machines) {
  double left = page.maxX();
  for (int machine = 0; machine < machines; machine++) {
    left = std::min(left, withItsTitle(placement, machine).minX());
  }
  return left - page.minX();
}

static double marginAtTheRight(const ScreenPlacement& placement, const PageRect& page, int machines) {
  double right = page.minX();
  for (int machine = 0; machine < machines; machine++) {
    right = std::max(right, placement.frameOf(machine).maxX());
  }
  return page.maxX() - right;
}

static void checkEvenMargins(const ScreenPlacement& placement, const PageRect& page, int machines) {
  CAPTURE(machines);
  CAPTURE(page.width());
  CAPTURE(page.height());
  CHECK(isEven(marginAbove(placement, page, machines), marginBelow(placement, page, machines)));
  CHECK(isEven(marginAtTheLeft(placement, page, machines), marginAtTheRight(placement, page, machines)));
}

TEST_CASE("Four Altos on an upright iPad have the same margin above their title bars, between the rows, below and at the sides") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_PORTRAIT_OVER_THE_HOME_INDICATOR, 4).placement();
  CHECK_FALSE(placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 13.00, 50.67, 397.50, 530.00));
  CHECK(isAt(placement.frameOf(1), 423.50, 50.67, 397.50, 530.00));
  CHECK(isAt(placement.frameOf(2), 13.00, 631.33, 397.50, 530.00));
  CHECK(isAt(placement.frameOf(3), 423.50, 631.33, 397.50, 530.00));
}

TEST_CASE("The overview has even margins round the Altos with their title bars, whatever the page and the Altos") {
  for (const AltoPage& page : PAGES) {
    for (int machines = 1; machines <= 9; machines++) {
      checkEvenMargins(OverviewArrangement(page, machines).placement(), page.rect(), machines);
    }
  }
}

TEST_CASE("With focus, the margins round the Altos with their title bars are even, whatever the page and the Altos") {
  for (const AltoPage& page : PAGES) {
    for (const ScreenScaling* scaling : std::vector<const ScreenScaling*>({ &FILL, &WHOLE_PIXELS })) {
      checkEvenMargins(FocusArrangement(page, 1, 0, *scaling).placement(), page.rect(), 1);
    }
  }
  const ScreenPlacement placement = FocusArrangement(IPAD_PORTRAIT, 3, 1, WHOLE_PIXELS).placement();
  CHECK(isEven(marginAbove(placement, IPAD_PORTRAIT.rect(), 3), marginBelow(placement, IPAD_PORTRAIT.rect(), 3)));
  CHECK(isEven(marginAbove(placement, IPAD_PORTRAIT.rect(), 3), withItsTitle(placement, 0).minY() - placement.frameOf(1).maxY()));
}

TEST_CASE("Alone, an Alto and its title bar are in the middle of the page") {
  for (const AltoPage& page : PAGES) {
    checkEvenMargins(AloneArrangement(page, 0).placement(), page.rect(), 1);
  }
}

TEST_CASE("With the title bars hidden the margins are even round the screens alone, which are as large as with the bars") {
  const AltoPage        page   = IPAD_PORTRAIT_OVER_THE_HOME_INDICATOR.withTitleBars(TitleBars::hidden());
  const ScreenPlacement hidden = OverviewArrangement(page, 4).placement();
  CHECK(isAt(hidden.frameOf(0), 13.00, 38.00, 397.50, 530.00));
  CHECK(isAt(hidden.frameOf(1), 423.50, 38.00, 397.50, 530.00));
  CHECK(isAt(hidden.frameOf(2), 13.00, 606.00, 397.50, 530.00));
  CHECK(isAt(hidden.frameOf(3), 423.50, 606.00, 397.50, 530.00));
  CHECK(hidden.zoom() == OverviewArrangement(IPAD_PORTRAIT_OVER_THE_HOME_INDICATOR, 4).placement().zoom());
}

TEST_CASE("Hidden title bars have the place of the ones that show, over no screen, for the pointer that looks for them") {
  const ScreenPlacement hidden = FocusArrangement(IPAD_PORTRAIT.withTitleBars(TitleBars::hidden()), 2, 1, FILL).placement();
  CHECK(isAt(hidden.frameOf(0), 379.50, 1086.00, 75.00, 100.00));
  CHECK(isAt(hidden.frameOf(1), 27.00, 38.00, 780.00, 1040.00));
  CHECK(hidden.titleOf(1).minY() == 0);
}
