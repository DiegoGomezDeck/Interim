#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "panels/EdgePanels.hpp"
#include "room/FocusLayout.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"

#include <cmath>


static const double ALTO_WIDTH              = 606;
static const double ALTO_HEIGHT             = 808;
static const double PIXELS_PER_POINT        = 2;
static const double IPHONE_PIXELS_PER_POINT = 3;

TEST_CASE("PixelPerfectScaling takes the most whole pixels for each Alto point that fit") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.pointsPerAltoPoint(834 / ALTO_WIDTH, PIXELS_PER_POINT) == doctest::Approx(1));
  CHECK(scaling.pointsPerAltoPoint(1032 / ALTO_WIDTH, PIXELS_PER_POINT) == doctest::Approx(1.5));
}

TEST_CASE("PixelPerfectScaling fits the screen when less than one pixel for each Alto point fits") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.pointsPerAltoPoint(400 / ALTO_HEIGHT, PIXELS_PER_POINT) == doctest::Approx(400 / ALTO_HEIGHT));
}

TEST_CASE("PixelPerfectScaling needs no smoothing") {
  const PixelPerfectScaling scaling;
  CHECK_FALSE(scaling.isSmooth(834 / ALTO_WIDTH, PIXELS_PER_POINT));
  CHECK_FALSE(scaling.isSmooth(1032 / ALTO_WIDTH, PIXELS_PER_POINT));
}

TEST_CASE("AntialiasedScaling fills the room there is smoothly") {
  const AntialiasedScaling scaling;
  const double             fitting = 834 / ALTO_WIDTH;
  CHECK(scaling.pointsPerAltoPoint(fitting, PIXELS_PER_POINT) == doctest::Approx(fitting));
  CHECK(scaling.isSmooth(fitting, PIXELS_PER_POINT));
}

TEST_CASE("AntialiasedScaling needs no smoothing when its fill takes whole pixels for each Alto point") {
  const AntialiasedScaling scaling;
  CHECK_FALSE(scaling.isSmooth(1, PIXELS_PER_POINT));
  CHECK_FALSE(scaling.isSmooth(1.5, PIXELS_PER_POINT));
  CHECK_FALSE(scaling.isSmooth(2.0 / 3, 3));
}

TEST_CASE("AntialiasedScaling takes the whole pixels for each Alto point its fill is less than a tenth above, so the Alto's stippled grays keep their pattern") {
  const AntialiasedScaling scaling;
  const double             justAbove2Pixels = 814 / ALTO_HEIGHT;
  const double             justAbove1Pixel  = 1.05 / PIXELS_PER_POINT;
  CHECK(scaling.pointsPerAltoPoint(justAbove2Pixels, PIXELS_PER_POINT) == doctest::Approx(1));
  CHECK_FALSE(scaling.isSmooth(justAbove2Pixels, PIXELS_PER_POINT));
  CHECK(scaling.pointsPerAltoPoint(justAbove1Pixel, PIXELS_PER_POINT) == doctest::Approx(0.5));
  CHECK(scaling.pointsPerAltoPoint(3.2 / IPHONE_PIXELS_PER_POINT, IPHONE_PIXELS_PER_POINT) == doctest::Approx(1));
}

TEST_CASE("AntialiasedScaling centres a screen 3 per cent above four pixels for each Alto point at four pixels on an iPhone, where an iPad fills the same view") {
  const AntialiasedScaling scaling;
  const PageRect           view(0, 0, 834, 1134);
  const PageRect           screen = scaling.screenInView(view, PageSize(ALTO_WIDTH, ALTO_HEIGHT), IPHONE_PIXELS_PER_POINT);
  CHECK(screen.minX() == doctest::Approx(13));
  CHECK(screen.minY() == doctest::Approx(85.0 / 3));
  CHECK(screen.width() == doctest::Approx(808));
  CHECK(screen.height() == doctest::Approx(3232.0 / 3));
  CHECK_FALSE(scaling.isSmooth(834 / ALTO_WIDTH, IPHONE_PIXELS_PER_POINT));
  CHECK(scaling.screenInView(view, PageSize(ALTO_WIDTH, ALTO_HEIGHT), PIXELS_PER_POINT).width() == doctest::Approx(834));
}

TEST_CASE("AntialiasedScaling fills smoothly from a tenth above whole pixels for each Alto point, and below one pixel") {
  const AntialiasedScaling scaling;
  const double             aTenthAbove2Pixels = 2.2 / PIXELS_PER_POINT;
  const double             belowOnePixel      = 0.95 / PIXELS_PER_POINT;
  CHECK(scaling.pointsPerAltoPoint(aTenthAbove2Pixels, PIXELS_PER_POINT) == doctest::Approx(aTenthAbove2Pixels));
  CHECK(scaling.isSmooth(aTenthAbove2Pixels, PIXELS_PER_POINT));
  CHECK(scaling.pointsPerAltoPoint(belowOnePixel, PIXELS_PER_POINT) == doctest::Approx(belowOnePixel));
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
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 24, 834, 870), ALTO, PIXELS_PER_POINT) == PageRect(0, -138, 834, 1194));
}

TEST_CASE("PixelPerfectScaling keeps the top of the screen at the top of the page the panels leave free when they leave less than it takes") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 0, 834, 800), ALTO, PIXELS_PER_POINT) == PageRect(0, -193, 834, 1194));
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 100, 834, 700), ALTO, PIXELS_PER_POINT) == PageRect(0, -93, 834, 1194));
}

TEST_CASE("PixelPerfectScaling keeps the whole screen on the page when the panels leave less free than it takes") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 500, 834, 694), ALTO, PIXELS_PER_POINT) == PageRect(0, 193, 834, 1194));
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(234, 0, 600, 1194), ALTO, PIXELS_PER_POINT) == PageRect(114, 0, 834, 1194));
}

TEST_CASE("PixelPerfectScaling moves the screen by whole pixels only, so its points stay sharp") {
  const PixelPerfectScaling scaling;
  const PageRect            frame = scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 0, 633.5, 1194), ALTO, PIXELS_PER_POINT);
  const double              pixel = frame.minX() * PIXELS_PER_POINT;
  CHECK(pixel == doctest::Approx(std::round(pixel)));
  CHECK(frame.minX() == doctest::Approx(-100.25).epsilon(0.01));
  CHECK(scaling.screenViewFrame(IPAD_11_PAGE, PageRect(0, 61.4, 834, 1000), ALTO, PIXELS_PER_POINT).minY() == doctest::Approx(-35.5));
}

static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);
static const PageRect IPAD_13_LANDSCAPE(0, 0, 1376, 1032);

TEST_CASE("ScreenScaling tells where the antialiased screen is in its view, in its proportions, centred across on whole pixels") {
  const AntialiasedScaling scaling;
  const PageRect           screen = scaling.screenIn(IPAD_13_LANDSCAPE, IPAD_13_LANDSCAPE, ALTO, PIXELS_PER_POINT);
  CHECK(screen.minX() == doctest::Approx(301));
  CHECK(screen.minY() == doctest::Approx(0));
  CHECK(screen.width() == doctest::Approx(606 * 1032 / ALTO_HEIGHT));
  CHECK(screen.height() == doctest::Approx(1032));
}

TEST_CASE("ScreenScaling centres the antialiased screen of an 11-inch iPad in landscape, 3 per cent above two pixels for each Alto point, at two pixels on whole pixels") {
  const AntialiasedScaling scaling;
  CHECK(scaling.screenIn(IPAD_11_LANDSCAPE, IPAD_11_LANDSCAPE, ALTO, PIXELS_PER_POINT) == PageRect(294, 13, 606, 808));
}

TEST_CASE("ScreenScaling tells where the pixel perfect screen is in the page, the size of its whole pixels, in the middle") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.screenIn(IPAD_11_PAGE, IPAD_11_PAGE, ALTO, PIXELS_PER_POINT) == PageRect(114, 193, 606, 808));
  CHECK(scaling.screenIn(IPAD_11_PAGE, PageRect(0, 0, 634, 1194), ALTO, PIXELS_PER_POINT) == PageRect(14, 193, 606, 808));
}

TEST_CASE("ScreenScaling centres the screen in the view it is given, wherever the view is on the page") {
  const AntialiasedScaling scaling;
  CHECK(scaling.screenInView(PageRect(10, 20, 606, 1000), ALTO, PIXELS_PER_POINT) == PageRect(10, 116, 606, 808));
  CHECK(scaling.screenInView(PageRect(10, 20, 1000, 808), ALTO, PIXELS_PER_POINT) == PageRect(207, 20, 606, 808));
}

TEST_CASE("ScreenScaling keeps a screen as tall as its view inside it, though the screen's height comes out a hair taller") {
  const AntialiasedScaling scaling;
  const PageRect           thumbnail(668, 182, 166, 221);
  CHECK(scaling.screenInView(thumbnail, ALTO, PIXELS_PER_POINT).minY() == doctest::Approx(182));
}

TEST_CASE("ScreenScaling centres the screen down its view on whole pixels") {
  const AntialiasedScaling scaling;
  CHECK(scaling.screenInView(PageRect(10, 20, 606, 1001.3), ALTO, PIXELS_PER_POINT).minY() == doctest::Approx(116.5));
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

static const PageRect IPHONE_15_PAGE(0, 59, 393, 759);

TEST_CASE("AntialiasedScaling centres the screen in the page an iPhone 15 leaves below its Dynamic Island in portrait, and moves it up into what the keyboard leaves free") {
  const AntialiasedScaling scaling;
  EdgePanels               panels;
  panels.add(Edge::BOTTOM, 235.8);
  const PageRect closed = scaling.screenIn(IPHONE_15_PAGE, panels.freeIn(IPHONE_15_PAGE), ALTO, IPHONE_PIXELS_PER_POINT);
  panels.open(Edge::BOTTOM);
  const PageRect open = scaling.screenIn(IPHONE_15_PAGE, panels.freeIn(IPHONE_15_PAGE), ALTO, IPHONE_PIXELS_PER_POINT);
  CHECK(closed.minX() == doctest::Approx(0));
  CHECK(closed.minY() == doctest::Approx(59 + 352.0 / 3));
  CHECK(closed.width() == doctest::Approx(393));
  CHECK(closed.height() == doctest::Approx(393 * ALTO_HEIGHT / ALTO_WIDTH));
  CHECK(open.minY() == doctest::Approx(59));
  CHECK(open.height() == doctest::Approx(523.2));
}

static const PageRect IPAD_11_SAFE_PAGE(0, 24, 834, 1150);

TEST_CASE("PixelPerfectScaling centres the exact screen in the page an 11-inch iPad leaves free in portrait, and moves it up into what the keyboard leaves free") {
  const PixelPerfectScaling scaling;
  EdgePanels                panels;
  panels.add(Edge::BOTTOM, 280);
  const PageRect closed = scaling.screenIn(IPAD_11_SAFE_PAGE, panels.freeIn(IPAD_11_SAFE_PAGE), ALTO, PIXELS_PER_POINT);
  panels.open(Edge::BOTTOM);
  const PageRect open = scaling.screenIn(IPAD_11_SAFE_PAGE, panels.freeIn(IPAD_11_SAFE_PAGE), ALTO, PIXELS_PER_POINT);
  CHECK(closed == PageRect(114, 195, 606, 808));
  CHECK(open == PageRect(114, 55, 606, 808));
}

TEST_CASE("AntialiasedScaling shrinks the screen into all the height the keyboard leaves free when it leaves less than the screen takes") {
  const AntialiasedScaling scaling;
  EdgePanels               panels;
  panels.add(Edge::BOTTOM, 280);
  panels.open(Edge::BOTTOM);
  const PageRect screen = scaling.screenIn(IPAD_11_PAGE, panels.freeIn(IPAD_11_PAGE), ALTO, PIXELS_PER_POINT);
  CHECK(screen.minY() == doctest::Approx(0));
  CHECK(screen.height() == doctest::Approx(914));
}

static const PageRect IPAD_11_LANDSCAPE_FREE(0, 0, 834, 814);
static const double   ROOM_GAP   = 8;
static const double   NO_CAPTION = 0;

TEST_CASE("PixelPerfectScaling keeps the screen inside a thumbnail of a room too small for one pixel for each Alto point, as the right strip of an 11-inch iPad in landscape, by fitting it smoothly") {
  const PixelPerfectScaling scaling;
  const PageRect            thumbnail = FocusLayout(IPAD_11_LANDSCAPE_FREE, 3, 0, ALTO, ROOM_GAP, NO_CAPTION).frameOf(1);
  const PageRect            screen    = scaling.screenInView(thumbnail, ALTO, PIXELS_PER_POINT);
  CHECK(thumbnail == PageRect(668, 182, 166, 221));
  CHECK(screen.minX() >= thumbnail.minX());
  CHECK(screen.minY() >= thumbnail.minY());
  CHECK(screen.maxX() <= thumbnail.maxX());
  CHECK(screen.maxY() <= thumbnail.maxY());
  CHECK(screen.width() == doctest::Approx(thumbnail.width()).epsilon(0.01));
  CHECK(scaling.isSmooth(166 / ALTO_WIDTH, PIXELS_PER_POINT));
}
