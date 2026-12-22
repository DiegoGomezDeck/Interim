#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/ScreenGrid.hpp"

#include <string>


static const PageSize ALTO(606, 808);
static const double   GAP        = 8;
static const double   NO_CAPTION = 0;
static const PageRect IPAD_11_PORTRAIT(0, 0, 834, 1194);
static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);
static const PageRect IPHONE_PORTRAIT(0, 0, 393, 852);
static const PageRect IPHONE_LANDSCAPE(0, 0, 852, 393);
static const PageRect WEB_WINDOW(0, 0, 1280, 720);
static const PageRect NARROW_WEB_WINDOW(0, 0, 720, 1000);

static std::string columnsByRows(const PageRect& area, int screens) {
  const ScreenGrid grid(area, screens, ALTO, GAP, NO_CAPTION);
  return std::to_string(grid.columns()) + " x " + std::to_string(grid.rows());
}

TEST_CASE("ScreenGrid makes one screen as big as its area allows with the Alto's proportions, in whole points, centred") {
  CHECK(ScreenGrid(IPAD_11_PORTRAIT, 1, ALTO, GAP, NO_CAPTION).frameOf(0) == PageRect(0, 41, 834, 1112));
  CHECK(ScreenGrid(IPAD_11_LANDSCAPE, 1, ALTO, GAP, NO_CAPTION).frameOf(0) == PageRect(284, 0, 625, 834));
}

TEST_CASE("ScreenGrid takes the columns and rows that give the biggest screens on a portrait page") {
  CHECK(columnsByRows(IPAD_11_PORTRAIT, 1) == "1 x 1");
  CHECK(columnsByRows(IPAD_11_PORTRAIT, 2) == "1 x 2");
  CHECK(columnsByRows(IPAD_11_PORTRAIT, 3) == "2 x 2");
  CHECK(columnsByRows(IPAD_11_PORTRAIT, 4) == "2 x 2");
  CHECK(columnsByRows(IPAD_11_PORTRAIT, 5) == "2 x 3");
  CHECK(columnsByRows(IPAD_11_PORTRAIT, 7) == "3 x 3");
  CHECK(columnsByRows(IPHONE_PORTRAIT, 2) == "1 x 2");
  CHECK(columnsByRows(IPHONE_PORTRAIT, 3) == "1 x 3");
  CHECK(columnsByRows(IPHONE_PORTRAIT, 4) == "2 x 2");
  CHECK(columnsByRows(IPHONE_PORTRAIT, 5) == "2 x 3");
  CHECK(columnsByRows(IPHONE_PORTRAIT, 7) == "2 x 4");
  CHECK(columnsByRows(NARROW_WEB_WINDOW, 2) == "1 x 2");
  CHECK(columnsByRows(NARROW_WEB_WINDOW, 3) == "2 x 2");
  CHECK(columnsByRows(NARROW_WEB_WINDOW, 5) == "2 x 3");
  CHECK(columnsByRows(NARROW_WEB_WINDOW, 7) == "3 x 3");
}

TEST_CASE("ScreenGrid takes the columns and rows that give the biggest screens on a landscape page") {
  CHECK(columnsByRows(IPAD_11_LANDSCAPE, 1) == "1 x 1");
  CHECK(columnsByRows(IPAD_11_LANDSCAPE, 2) == "2 x 1");
  CHECK(columnsByRows(IPAD_11_LANDSCAPE, 3) == "3 x 1");
  CHECK(columnsByRows(IPAD_11_LANDSCAPE, 4) == "2 x 2");
  CHECK(columnsByRows(IPAD_11_LANDSCAPE, 5) == "3 x 2");
  CHECK(columnsByRows(IPAD_11_LANDSCAPE, 7) == "4 x 2");
  CHECK(columnsByRows(IPHONE_LANDSCAPE, 2) == "2 x 1");
  CHECK(columnsByRows(IPHONE_LANDSCAPE, 3) == "3 x 1");
  CHECK(columnsByRows(IPHONE_LANDSCAPE, 4) == "4 x 1");
  CHECK(columnsByRows(IPHONE_LANDSCAPE, 5) == "5 x 1");
  CHECK(columnsByRows(IPHONE_LANDSCAPE, 7) == "4 x 2");
  CHECK(columnsByRows(WEB_WINDOW, 2) == "2 x 1");
  CHECK(columnsByRows(WEB_WINDOW, 3) == "3 x 1");
  CHECK(columnsByRows(WEB_WINDOW, 4) == "4 x 1");
  CHECK(columnsByRows(WEB_WINDOW, 5) == "3 x 2");
  CHECK(columnsByRows(WEB_WINDOW, 7) == "4 x 2");
}

TEST_CASE("ScreenGrid puts its screens in rows from the top left, gap apart, all of one size in whole points, the grid centred in its area") {
  const ScreenGrid two(IPAD_11_LANDSCAPE, 2, ALTO, GAP, NO_CAPTION);
  CHECK(two.frameOf(0) == PageRect(0, 22, 593, 790));
  CHECK(two.frameOf(1) == PageRect(601, 22, 593, 790));
  const ScreenGrid four(IPAD_11_PORTRAIT, 4, ALTO, GAP, NO_CAPTION);
  CHECK(four.frameOf(0) == PageRect(0, 43, 413, 550));
  CHECK(four.frameOf(1) == PageRect(421, 43, 413, 550));
  CHECK(four.frameOf(2) == PageRect(0, 601, 413, 550));
  CHECK(four.frameOf(3) == PageRect(421, 601, 413, 550));
  const ScreenGrid three(IPHONE_LANDSCAPE, 3, ALTO, GAP, NO_CAPTION);
  CHECK(three.frameOf(0) == PageRect(1, 11, 278, 370));
  CHECK(three.frameOf(1) == PageRect(287, 11, 278, 370));
  CHECK(three.frameOf(2) == PageRect(573, 11, 278, 370));
}

TEST_CASE("ScreenGrid places its screens from the corner of its area") {
  const ScreenGrid two(PageRect(100, 50, 1194, 834), 2, ALTO, GAP, NO_CAPTION);
  CHECK(two.frameOf(1) == PageRect(701, 72, 593, 790));
}

TEST_CASE("ScreenGrid centres the screens of a last row it does not fill") {
  const ScreenGrid three(IPAD_11_PORTRAIT, 3, ALTO, GAP, NO_CAPTION);
  CHECK(three.frameOf(1) == PageRect(421, 43, 413, 550));
  CHECK(three.frameOf(2) == PageRect(210, 601, 413, 550));
  const ScreenGrid five(IPAD_11_LANDSCAPE, 5, ALTO, GAP, NO_CAPTION);
  CHECK(five.frameOf(0) == PageRect(125, 0, 309, 413));
  CHECK(five.frameOf(2) == PageRect(759, 0, 309, 413));
  CHECK(five.frameOf(3) == PageRect(284, 421, 309, 413));
  CHECK(five.frameOf(4) == PageRect(601, 421, 309, 413));
  const ScreenGrid seven(WEB_WINDOW, 7, ALTO, GAP, NO_CAPTION);
  CHECK(seven.frameOf(3) == PageRect(919, 0, 267, 356));
  CHECK(seven.frameOf(4) == PageRect(231, 364, 267, 356));
  CHECK(seven.frameOf(6) == PageRect(781, 364, 267, 356));
  CHECK(ScreenGrid(IPHONE_PORTRAIT, 7, ALTO, GAP, NO_CAPTION).frameOf(6) == PageRect(119, 645, 155, 207));
}

TEST_CASE("ScreenGrid finds the screen under a point") {
  const ScreenGrid three(IPAD_11_PORTRAIT, 3, ALTO, GAP, NO_CAPTION);
  CHECK(three.screenAt(PagePoint(100, 100)) == 0);
  CHECK(three.screenAt(PagePoint(500, 300)) == 1);
  CHECK(three.screenAt(PagePoint(400, 700)) == 2);
  CHECK(three.screenAt(PagePoint(0, 43)) == 0);
}

TEST_CASE("ScreenGrid finds no screen in the gaps between its screens or around them") {
  const ScreenGrid three(IPAD_11_PORTRAIT, 3, ALTO, GAP, NO_CAPTION);
  CHECK_FALSE(three.screenAt(PagePoint(417, 300)).has_value());
  CHECK_FALSE(three.screenAt(PagePoint(100, 597)).has_value());
  CHECK_FALSE(three.screenAt(PagePoint(100, 700)).has_value());
  CHECK_FALSE(three.screenAt(PagePoint(5, 20)).has_value());
  CHECK_FALSE(three.screenAt(PagePoint(413, 300)).has_value());
}

static const double CAPTION = 20;

TEST_CASE("ScreenGrid leaves room for a caption under each screen: the screen fits its cell less the caption, and the caption, as wide as the screen, is right under it, the two centred together") {
  const ScreenGrid one(IPAD_11_LANDSCAPE, 1, ALTO, GAP, CAPTION);
  CHECK(one.frameOf(0) == PageRect(292, 0, 610, 814));
  CHECK(one.captionOf(0) == PageRect(292, 814, 610, 20));
  const ScreenGrid two(WEB_WINDOW, 2, ALTO, GAP, CAPTION);
  CHECK(two.frameOf(0) == PageRect(111, 0, 525, 700));
  CHECK(two.captionOf(0) == PageRect(111, 700, 525, 20));
  CHECK(two.frameOf(1) == PageRect(644, 0, 525, 700));
  CHECK(two.captionOf(1) == PageRect(644, 700, 525, 20));
}

TEST_CASE("ScreenGrid puts the gap between a caption and the screen of the next row") {
  const ScreenGrid two(IPAD_11_PORTRAIT, 2, ALTO, GAP, CAPTION);
  CHECK(two.frameOf(0) == PageRect(202, 0, 429, 573));
  CHECK(two.captionOf(0) == PageRect(202, 573, 429, 20));
  CHECK(two.frameOf(1) == PageRect(202, 601, 429, 573));
  CHECK(two.captionOf(1) == PageRect(202, 1174, 429, 20));
}

TEST_CASE("ScreenGrid finds the screen whose caption is under a point, as a tap on the name of an Alto is a tap on it") {
  const ScreenGrid two(IPAD_11_PORTRAIT, 2, ALTO, GAP, CAPTION);
  CHECK(two.screenAt(PagePoint(400, 580)) == 0);
  CHECK(two.screenAt(PagePoint(400, 1190)) == 1);
  CHECK_FALSE(two.screenAt(PagePoint(400, 597)).has_value());
}
