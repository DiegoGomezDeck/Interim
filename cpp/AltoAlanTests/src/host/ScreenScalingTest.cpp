#include "doctest.h"

#include "AntialiasedScaling.hpp"
#include "EdgePanels.hpp"
#include "GeometryPrinting.hpp"
#include "PixelPerfectScaling.hpp"

#include <cmath>


static const double ALTO_WIDTH       = 606;
static const double ALTO_HEIGHT      = 808;
static const double PIXELS_PER_POINT = 2;

TEST_CASE("PixelPerfectScaling takes the most whole pixels for each Alto point that fit") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.pointsPerAltoPoint(834 / ALTO_WIDTH, PIXELS_PER_POINT) == doctest::Approx(1));
  CHECK(scaling.pointsPerAltoPoint(1032 / ALTO_WIDTH, PIXELS_PER_POINT) == doctest::Approx(1.5));
}

TEST_CASE("PixelPerfectScaling takes one pixel when less than one fits") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.pointsPerAltoPoint(400 / ALTO_HEIGHT, PIXELS_PER_POINT) == doctest::Approx(0.5));
}

TEST_CASE("PixelPerfectScaling needs no smoothing") {
  const PixelPerfectScaling scaling;
  CHECK_FALSE(scaling.isSmooth());
}

TEST_CASE("AntialiasedScaling fills the room there is smoothly") {
  const AntialiasedScaling scaling;
  const double             fitting = 834 / ALTO_WIDTH;
  CHECK(scaling.pointsPerAltoPoint(fitting, PIXELS_PER_POINT) == doctest::Approx(fitting));
  CHECK(scaling.isSmooth());
}

static const PageSize ALTO(ALTO_WIDTH, ALTO_HEIGHT);
static const PageRect IPAD_11_PAGE(0, 0, 834, 1194);

TEST_CASE("AntialiasedScaling shows the screen in all the page that the panels leave free") {
  const AntialiasedScaling scaling;
  const PageRect           free(0, 0, 634, 1194);
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, free, ALTO, PIXELS_PER_POINT) == free);
}

TEST_CASE("PixelPerfectScaling keeps the size the screen has on the whole page and centres it in the page the panels leave free") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, IPAD_11_PAGE, ALTO, PIXELS_PER_POINT) == IPAD_11_PAGE);
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 0, 634, 1194), ALTO, PIXELS_PER_POINT) == PageRect(-100, 0, 834, 1194));
}

TEST_CASE("PixelPerfectScaling keeps the whole screen on the page when the panels leave less free than it takes") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 0, 834, 800), ALTO, PIXELS_PER_POINT) == PageRect(0, -193, 834, 1194));
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(234, 0, 600, 1194), ALTO, PIXELS_PER_POINT) == PageRect(114, 0, 834, 1194));
}

TEST_CASE("PixelPerfectScaling moves the screen by whole pixels only, so its points stay sharp") {
  const PixelPerfectScaling scaling;
  const PageRect            frame = scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 0, 633.5, 1194), ALTO, PIXELS_PER_POINT);
  const double              pixel = frame.minX() * PIXELS_PER_POINT;
  CHECK(pixel == doctest::Approx(std::round(pixel)));
  CHECK(frame.minX() == doctest::Approx(-100.25).epsilon(0.01));
}

static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);

TEST_CASE("ScreenScaling tells where the antialiased screen is in its view, in its proportions and centred on whole pixels") {
  const AntialiasedScaling scaling;
  const PageRect           screen = scaling.screenIn(IPAD_11_LANDSCAPE, IPAD_11_LANDSCAPE, ALTO, PIXELS_PER_POINT);
  CHECK(screen.minX() == doctest::Approx(284));
  CHECK(screen.minY() == doctest::Approx(0));
  CHECK(screen.width() == doctest::Approx(606 * 834 / ALTO_HEIGHT));
  CHECK(screen.height() == doctest::Approx(834));
}

TEST_CASE("ScreenScaling tells where the pixel perfect screen is in the page, the size of its whole pixels") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.screenIn(IPAD_11_PAGE, IPAD_11_PAGE, ALTO, PIXELS_PER_POINT) == PageRect(114, 193, 606, 808));
  CHECK(scaling.screenIn(IPAD_11_PAGE, PageRect(0, 0, 634, 1194), ALTO, PIXELS_PER_POINT) == PageRect(14, 193, 606, 808));
}

TEST_CASE("ScreenScaling tells where the screen is in the view it is given, wherever the view is on the page") {
  const AntialiasedScaling scaling;
  CHECK(scaling.screenInView(PageRect(10, 20, 606, 1000), ALTO, PIXELS_PER_POINT) == PageRect(10, 116, 606, 808));
}

TEST_CASE("AntialiasedScaling fits the screen to the 534 points the keyboard and the keyset leave free on an 11-inch iPad in portrait, as wide with the info panel open over it as without, where docked it left 174, a fifth of the page") {
  const AntialiasedScaling scaling;
  EdgePanels               panels;
  panels.add(Edge::BOTTOM, 280);
  panels.add(Edge::LEFT, 300);
  panels.addOverlay(Edge::RIGHT, 360);
  panels.open(Edge::BOTTOM);
  panels.open(Edge::LEFT);
  const PageRect closed = scaling.screenIn(IPAD_11_PAGE, panels.freeIn(IPAD_11_PAGE), ALTO, PIXELS_PER_POINT);
  panels.open(Edge::RIGHT);
  const PageRect open = scaling.screenIn(IPAD_11_PAGE, panels.freeIn(IPAD_11_PAGE), ALTO, PIXELS_PER_POINT);
  CHECK(panels.freeIn(IPAD_11_PAGE) == PageRect(300, 0, 534, 914));
  CHECK(open.width() == doctest::Approx(534));
  CHECK(open == closed);
}
