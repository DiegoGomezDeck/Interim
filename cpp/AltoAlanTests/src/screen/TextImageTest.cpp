#include "doctest.h"

#include "screen/TextImage.hpp"

#include <vector>


TEST_CASE("TextImage starts empty, as tall as its font's line of text") {
  const int       height = 12;
  const TextImage image(height);
  CHECK(image.width() == 0);
  CHECK(image.height() == height);
}

TEST_CASE("TextImage appends a character block to its right: width bits of each bitmap word, from the MSB, placed HD scan lines below the top of the line (manual 3, CONVERT)") {
  const int                         height = 4;
  const int                         width  = 3;
  const int                         hd     = 1;
  const std::vector<unsigned short> bitmap = { 0120000, 0040000 };
  TextImage                         image(height);
  image.appendBlock(width, hd, bitmap);
  CHECK(image.width() == width);
  CHECK_FALSE(image.isBlack(0, 0));
  CHECK(image.isBlack(0, 1));
  CHECK_FALSE(image.isBlack(1, 1));
  CHECK(image.isBlack(2, 1));
  CHECK(image.isBlack(1, 2));
  CHECK_FALSE(image.isBlack(0, 2));
  CHECK_FALSE(image.isBlack(1, 3));
}

TEST_CASE("TextImage puts each appended block right after the previous one, with no space between characters") {
  const int                         height = 1;
  const std::vector<unsigned short> dot    = { 0100000 };
  TextImage                         image(height);
  image.appendBlock(2, 0, dot);
  image.appendBlock(3, 0, dot);
  CHECK(image.width() == 5);
  CHECK(image.isBlack(0, 0));
  CHECK_FALSE(image.isBlack(1, 0));
  CHECK(image.isBlack(2, 0));
  CHECK_FALSE(image.isBlack(4, 0));
}

TEST_CASE("TextImage counts its black pixels, so a test can tell a blank image from a drawn one") {
  const std::vector<unsigned short> bitmap = { 0160000, 0100000 };
  TextImage                         image(2);
  image.appendBlock(4, 0, bitmap);
  CHECK(image.blackPixels() == 4);
}
