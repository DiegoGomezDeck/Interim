#ifndef SwatTitle_hpp
#define SwatTitle_hpp

#include "display/FrameBuffer.hpp"
#include "screen/TextImage.hpp"


class SwatTitle {
private:
  static const int HEIGHT     = 12;
  static const int WORD_WIDTH = 16;

  static TextImage image();

public:
  static bool isOn(const FrameBuffer& frame);

};


#endif
