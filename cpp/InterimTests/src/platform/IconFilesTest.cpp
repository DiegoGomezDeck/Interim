#include "doctest.h"

#include "icon/IconDrawing.hpp"
#include "icon/IconFiles.hpp"
#include "images/ICOEncoder.hpp"
#include "platform/PicturesOfTheRepository.hpp"
#include "room/DrawingColors.hpp"
#include "splash/PixelArt.hpp"

#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>


static std::string errorsOf(const std::vector<std::string>& arguments, int status) {
  std::ostringstream errors;
  CHECK(IconFiles::run(arguments, errors) == status);
  return errors.str();
}

static std::vector<unsigned char> bytesOf(const std::string& path) {
  std::ifstream file(PicturesOfTheRepository::pathOf(path), std::ios::binary);
  return std::vector<unsigned char>(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

TEST_CASE("The icons of the web and of iOS are what IconDrawing paints with the drawing of the Alto with its keyboard: ./build-icons.sh makes them again") {
  const IconDrawing drawing;
  for (const IconFile& file : IconFiles::all()) {
    INFO(file.path());
    const PNGPicture picture = PNGPicture::read(PicturesOfTheRepository::pathOf(file.path()));
    const int        pixels  = file.pixels();
    REQUIRE(picture.width() == pixels);
    REQUIRE(picture.height() == pixels);
    CHECK(PicturesOfTheRepository::pixelsThatDiffer(picture, [&drawing, pixels](int row) { return drawing.rowsPainted(pixels, row, 1); }) == 0);
    CHECK(picture.opacityAt(0, 0) == (file.isRounded() ? 0 : 0xff));
    CHECK(picture.opacityAt(pixels / 2, 0) == 0xff);
  }
}

TEST_CASE("IconDrawing shows the gray desktop of Smalltalk and its white windows on the screen of the Alto") {
  const ColorCanvas painted = IconDrawing().rowsPainted(1024, 170, 50);
  CHECK(painted.colorAt(640, 170) == PixelArt::DESKTOP);
  CHECK(painted.colorAt(400, 200) == DrawingColors::WHITE);
}

TEST_CASE("favicon.ico holds the icons of 16, 32 and 48 pixels") {
  ICOEncoder encoder;
  for (const int pixels : { 16, 32, 48 }) {
    encoder.add(pixels, bytesOf("Emscripten/InterimAppEmscripten/html/icons/favicon-" + std::to_string(pixels) + ".png"));
  }
  CHECK(bytesOf("Emscripten/InterimAppEmscripten/html/favicon.ico") == encoder.encoded());
}

TEST_CASE("IconFiles tells how to use it when it has not the folder of the repository") {
  CHECK(errorsOf({}, 2) == "usage: icon-pictures <repository>\n");
}

TEST_CASE("IconFiles says why it cannot write the icons") {
  CHECK(errorsOf({ "/nowhere" }, 1) == "icon-pictures: cannot write /nowhere/Emscripten/InterimAppEmscripten/html/icons/favicon-16.png\n");
}
