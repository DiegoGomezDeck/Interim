#include "doctest.h"

#include "images/PNGEncoder.hpp"
#include "images/PNGPicture.hpp"

#include <stdexcept>
#include <vector>


TEST_CASE("PNGPicture reads the colors PNGEncoder writes, each pixel as red, green and blue") {
  const std::vector<unsigned char> rows    = { 0xff, 0, 0, 0, 0xff, 0, 0, 0, 0xff, 0x12, 0x14, 0x17 };
  const PNGPicture                 picture = PNGPicture(PNGEncoder::encodeColors(2, 2, rows));
  CHECK(picture.width() == 2);
  CHECK(picture.height() == 2);
  CHECK(picture.colorAt(0, 0) == 0xff0000);
  CHECK(picture.colorAt(1, 0) == 0x00ff00);
  CHECK(picture.colorAt(0, 1) == 0x0000ff);
  CHECK(picture.colorAt(1, 1) == 0x121417);
}

TEST_CASE("PNGPicture reads a black and white picture, eight pixels in a byte") {
  const PNGPicture picture = PNGPicture(PNGEncoder::encode(10, 1, { 0x7f, 0x80 }));
  CHECK(picture.colorAt(0, 0) == 0x000000);
  CHECK(picture.colorAt(1, 0) == 0xffffff);
  CHECK(picture.colorAt(8, 0) == 0xffffff);
  CHECK(picture.colorAt(9, 0) == 0x000000);
}

TEST_CASE("PNGPicture refuses a picture cut short, and a file that is not there") {
  std::vector<unsigned char> png = PNGEncoder::encodeColors(1, 1, { 1, 2, 3 });
  png.resize(png.size() / 2);
  CHECK_THROWS_AS(PNGPicture picture(png), std::runtime_error);
  CHECK_THROWS_AS(PNGPicture::read("/nowhere/picture.png"), std::runtime_error);
}
