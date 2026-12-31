#include "doctest.h"

#include "platform/PicturesOfTheRepository.hpp"
#include "splash/SplashDrawing.hpp"

#include <string>


TEST_CASE("The splash of the web and the one of iOS are what SplashDrawing paints with the drawing of the whole Alto: ./build-splash.sh makes them again") {
  const SplashDrawing drawing(PNGPicture::read(PicturesOfTheRepository::pathOf("tools/splash/motto.png")));
  const auto          check = [&drawing](const std::string& path, int scale) {
    INFO(path);
    const PNGPicture picture = PNGPicture::read(PicturesOfTheRepository::pathOf(path));
    REQUIRE(picture.width() == SplashDrawing::WIDTH * scale);
    REQUIRE(picture.height() == SplashDrawing::HEIGHT * scale);
    CHECK(PicturesOfTheRepository::pixelsThatDiffer(picture, [&drawing, scale](int row) { return drawing.rowsPainted(scale, row, 1); }) == 0);
  };
  check("Emscripten/InterimAppEmscripten/html/splash.png", 2);
  check("iOS/Interim/LooseAlto.png", 1);
}
