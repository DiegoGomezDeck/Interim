#ifndef PicturesOfTheRepository_hpp
#define PicturesOfTheRepository_hpp

#include "images/PNGPicture.hpp"
#include "splash/ColorCanvas.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <functional>
#include <string>


class PicturesOfTheRepository {
private:
  static const int ROWS_COMPARED = 128;
  static const int ROUNDING      = 2;

  static int distance(int color, int other) {
    int farthest = 0;
    for (const int shift : { 16, 8, 0 }) {
      farthest = std::max(farthest, std::abs(((color >> shift) & 0xff) - ((other >> shift) & 0xff)));
    }
    return farthest;
  }

public:
  static std::string pathOf(const std::string& path) {
    return (std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / path).string();
  }

  static int pixelsThatDiffer(const PNGPicture& picture, const std::function<ColorCanvas(int)>& rowPainted) {
    int different = 0;
    for (int row = 0; row < picture.height(); row += std::max(1, picture.height() / ROWS_COMPARED)) {
      const ColorCanvas painted = rowPainted(row);
      for (int x = 0; x < picture.width(); x++) {
        different += distance(painted.colorAt(x, row), picture.colorAt(x, row)) > ROUNDING ? 1 : 0;
      }
    }
    return different;
  }

};


#endif
