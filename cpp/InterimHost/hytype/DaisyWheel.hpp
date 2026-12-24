#ifndef DaisyWheel_hpp
#define DaisyWheel_hpp

#include "hytype/DaisyWheelGlyphs.hpp"


class DaisyWheel {
private:
  static constexpr int FIRST = 040;

  static int petalOf(int character);

public:
  static constexpr int WIDTH    = DaisyWheelGlyphs::WIDTH;
  static constexpr int HEIGHT   = DaisyWheelGlyphs::HEIGHT;
  static constexpr int BASELINE = DaisyWheelGlyphs::BASELINE;

  static bool hasInk(int character, int row, int column);

};


#endif
