#include "doctest.h"

#include "fakes/AltoScreenFake.hpp"
#include "screen/ScreenRGBA.hpp"


static const int           RGBA_BYTES = 4;
static const unsigned char OPAQUE     = 255;
static const unsigned char BLACK      = 0;
static const unsigned char WHITE      = 255;

static void checkPoint(const ScreenRGBA& image, int x, int y, unsigned char shade) {
  const unsigned char* const point = image.bytes() + (y * AltoScreenFake::WIDTH + x) * RGBA_BYTES;
  CHECK(point[0] == shade);
  CHECK(point[1] == shade);
  CHECK(point[2] == shade);
  CHECK(point[3] == OPAQUE);
}

TEST_CASE("ScreenRGBA holds four bytes, red, green, blue and alpha, for every point of the screen") {
  AltoScreenFake screen;
  ScreenRGBA     image(&screen);
  CHECK(image.byteCount() == AltoScreenFake::WIDTH * AltoScreenFake::HEIGHT * RGBA_BYTES);
}

TEST_CASE("ScreenRGBA paints a 1 bit black and a 0 bit white, opaque, the leftmost bit (100000B) of a scanline's first word at x 0") {
  const unsigned short leftmostAndRightmost = 0100001;
  AltoScreenFake       screen;
  ScreenRGBA           image(&screen);
  screen.draw(1, 0, leftmostAndRightmost);
  image.paint();
  checkPoint(image, 0, 1, BLACK);
  checkPoint(image, 1, 1, WHITE);
  checkPoint(image, 15, 1, BLACK);
  checkPoint(image, 0, 0, WHITE);
  checkPoint(image, 0, 2, WHITE);
}

TEST_CASE("ScreenRGBA paints the points of the next word from x 16, and only as many points as the screen is wide") {
  const unsigned short allBlack = 0177777;
  AltoScreenFake       screen;
  ScreenRGBA           image(&screen);
  screen.draw(2, 1, allBlack);
  image.paint();
  checkPoint(image, 15, 2, WHITE);
  checkPoint(image, 16, 2, BLACK);
  checkPoint(image, AltoScreenFake::WIDTH - 1, 2, BLACK);
}

TEST_CASE("ScreenRGBA paints the screen as it is when painted again") {
  const unsigned short leftmost = 0100000;
  AltoScreenFake       screen;
  ScreenRGBA           image(&screen);
  screen.draw(0, 0, leftmost);
  image.paint();
  screen.draw(0, 0, 0);
  image.paint();
  checkPoint(image, 0, 0, WHITE);
}

TEST_CASE("ScreenRGBA reads each word of the screen once to paint it") {
  AltoScreenFake screen;
  ScreenRGBA     image(&screen);
  image.paint();
  CHECK(screen.wordsRead() == AltoScreenFake::HEIGHT * AltoScreenFake::SCANLINE_WORDS);
}
