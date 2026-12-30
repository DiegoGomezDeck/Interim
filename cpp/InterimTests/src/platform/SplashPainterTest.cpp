#include "doctest.h"

#include "images/PNGEncoder.hpp"
#include "room/DrawingColors.hpp"
#include "splash/SplashPainter.hpp"

#include <vector>


static const int WHITE = 0xffffff;
static const int BLACK = 0x000000;

static int redOf(int color) {
  return color >> 16;
}

TEST_CASE("SplashPainter paints a box in its color inside its edge, which is ink and as wide as the scale makes it") {
  SplashPainter painter(2, 40, 0, 40);
  painter.paint({ DrawnBox(PageRect(5, 5, 10, 10), 0, DrawingColors::CREAM, 1) });
  CHECK(painter.canvas().colorAt(9, 20) == WHITE);
  CHECK(painter.canvas().colorAt(10, 20) == DrawingColors::INK);
  CHECK(painter.canvas().colorAt(11, 20) == DrawingColors::INK);
  CHECK(painter.canvas().colorAt(12, 20) == DrawingColors::CREAM);
  CHECK(painter.canvas().colorAt(29, 20) == DrawingColors::INK);
  CHECK(painter.canvas().colorAt(30, 20) == WHITE);
}

TEST_CASE("SplashPainter paints a pixel that a box covers in part as much as it covers it") {
  SplashPainter painter(1, 10, 0, 10);
  painter.paint({ DrawnBox(PageRect(2.5, 2, 4, 4), 0, BLACK, 0) });
  CHECK(redOf(painter.canvas().colorAt(2, 3)) == 128);
  CHECK(painter.canvas().colorAt(3, 3) == BLACK);
}

TEST_CASE("SplashPainter rounds the corners of a box") {
  SplashPainter painter(1, 20, 0, 20);
  painter.paint({ DrawnBox(PageRect(0, 0, 20, 20), 10, BLACK, 0) });
  CHECK(painter.canvas().colorAt(0, 0) == WHITE);
  CHECK(redOf(painter.canvas().colorAt(3, 3)) < 255);
  CHECK(painter.canvas().colorAt(10, 0) != WHITE);
  CHECK(painter.canvas().colorAt(10, 10) == BLACK);
}

TEST_CASE("SplashPainter paints the shadow of a box at its right and down, darkest in its middle and softer away from it") {
  SplashPainter painter(1, 100, 0, 100);
  painter.paint({ DrawnBox::shadowOf(PageRect(20, 20, 50, 50), 4, BoxShadow(1)) });
  const ColorCanvas& canvas = painter.canvas();
  CHECK(redOf(canvas.colorAt(50, 51)) == doctest::Approx(255 * (1 - BoxShadow::OPACITY)).epsilon(0.02));
  CHECK(redOf(canvas.colorAt(75, 51)) == doctest::Approx(255 * (1 - BoxShadow::OPACITY / 2)).epsilon(0.04));
  CHECK(redOf(canvas.colorAt(15, 51)) > redOf(canvas.colorAt(80, 51)));
  CHECK(canvas.colorAt(99, 51) == WHITE);
}

TEST_CASE("SplashPainter stamps the black of a picture in a color, at the size of its place") {
  SplashPainter    painter(2, 20, 0, 10);
  const PNGPicture picture(PNGEncoder::encode(2, 1, { 0x40 }));
  painter.stamp(picture, PageRect(1, 1, 4, 2), DrawingColors::INK);
  CHECK(painter.canvas().colorAt(2, 2) == DrawingColors::INK);
  CHECK(painter.canvas().colorAt(5, 5) == DrawingColors::INK);
  CHECK(painter.canvas().colorAt(6, 2) == WHITE);
  CHECK(painter.canvas().colorAt(2, 6) == WHITE);
}

TEST_CASE("SplashPainter paints some rows of a picture as they are in the whole of it") {
  const std::vector<DrawnBox> boxes = { DrawnBox::shadowOf(PageRect(4, 4, 20, 20), 4, BoxShadow(0.5)), DrawnBox(PageRect(4, 4, 20, 20), 4, DrawingColors::CREAM, 1) };
  SplashPainter               whole(1, 40, 0, 40);
  SplashPainter               rows(1, 40, 20, 5);
  whole.paint(boxes);
  rows.paint(boxes);
  for (int x = 0; x < 40; x++) {
    CHECK(rows.canvas().colorAt(x, 22) == whole.canvas().colorAt(x, 22));
  }
}
