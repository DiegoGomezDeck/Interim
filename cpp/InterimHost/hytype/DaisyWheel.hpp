#ifndef DaisyWheel_hpp
#define DaisyWheel_hpp

#include "hytype/DaisyWheelGlyphs.hpp"


class DaisyWheel {
private:
  static constexpr int FIRST = 040;

  static constexpr int PETALS[DaisyWheelGlyphs::COUNT] = {
     2, 68, 70, 46, 44, 47, 69, 54, 60, 58, 61, 45,  3, 43,  5, 66,
    37, 33, 34, 35, 36, 38, 39, 40, 41, 42, 12, 31, 57, 48, 50, 65,
    62, 11,  8, 10, 22, 15,  9, 24, 17, 20, 29, 28, 21,  6, 19, 18,
    26, 27, 13, 14, 16, 23, 30,  4, 32, 25,  7, 53, 63, 51, 64, 55,
    56, 84, 78, 79, 76, 83, 89, 74, 87, 85, 72, 93, 77, 71, 82, 80,
    90, 92, 81, 88, 86, 91, 73,  0, 75, 94, 95, 49, 59, 67, 52,  1
  };

  static int glyphOf(int character);

public:
  static constexpr int WIDTH      = DaisyWheelGlyphs::WIDTH;
  static constexpr int HEIGHT     = DaisyWheelGlyphs::HEIGHT;
  static constexpr int BASELINE   = DaisyWheelGlyphs::BASELINE;
  static constexpr int ZERO_PETAL = 0;

  static int petalOf(int character);

  static int petalsBetween(int from, int to);

  static bool hasInk(int character, int row, int column);

};


#endif
