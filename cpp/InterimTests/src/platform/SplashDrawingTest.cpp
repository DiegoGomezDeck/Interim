#include "doctest.h"

#include "images/PNGPicture.hpp"
#include "splash/SplashDrawing.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <string>


static const int                   ROWS_APART = 16;
static const int                   ROUNDING   = 2;
static const std::filesystem::path REPOSITORY = std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / "..";
static const std::filesystem::path IOS_IMAGES = REPOSITORY / "iOS" / "Interim" / "Assets.xcassets" / "AltoAtRest.imageset";

static int distance(int color, int other) {
  int farthest = 0;
  for (const int shift : { 16, 8, 0 }) {
    farthest = std::max(farthest, std::abs(((color >> shift) & 0xff) - ((other >> shift) & 0xff)));
  }
  return farthest;
}

static int pixelsThatDiffer(const SplashDrawing& drawing, const PNGPicture& picture, int scale) {
  int different = 0;
  for (int row = 0; row < picture.height(); row += ROWS_APART) {
    const ColorCanvas painted = drawing.rowsPainted(scale, row, 1);
    for (int x = 0; x < picture.width(); x++) {
      different += distance(painted.colorAt(x, row), picture.colorAt(x, row)) > ROUNDING ? 1 : 0;
    }
  }
  return different;
}

TEST_CASE("The splash of the web and the ones of iOS are what SplashDrawing paints with the drawing of the whole Alto: ./build-splash.sh makes them again") {
  const SplashDrawing drawing(PNGPicture::read((REPOSITORY / "tools" / "splash" / "motto.png").string()));
  const auto          check = [&drawing](const std::filesystem::path& path, int scale) {
    INFO(path.string());
    const PNGPicture picture = PNGPicture::read(path.string());
    REQUIRE(picture.width() == SplashDrawing::WIDTH * scale);
    REQUIRE(picture.height() == SplashDrawing::HEIGHT * scale);
    CHECK(pixelsThatDiffer(drawing, picture, scale) == 0);
  };
  check(REPOSITORY / "Emscripten" / "InterimAppEmscripten" / "html" / "splash.png", 2);
  check(IOS_IMAGES / "AltoAtRest@2x.png", 2);
  check(IOS_IMAGES / "AltoAtRest@3x.png", 3);
}
