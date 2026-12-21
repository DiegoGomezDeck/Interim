#ifndef PressWidthsFake_hpp
#define PressWidthsFake_hpp

#include "press/PressWidths.hpp"


class PressWidthsFake : public PressWidths {
public:
  static const int SPACE_WIDTH = 50;

  double width(int fontSet, int font, int character) const override {
    if (character == ' ') {
      return SPACE_WIDTH;
    }
    return 100 * (fontSet + 1) + 10 * font + 1;
  }

};


#endif
