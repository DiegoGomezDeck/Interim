#include "SwatTitle.hpp"

#include "screen/ScreenImages.hpp"


TextImage SwatTitle::image() {
  TextImage swat(HEIGHT);
  swat.appendBlock(WORD_WIDTH, 0, { 0, 0034000, 0042000, 0042210, 0030210, 0004250, 0042251, 0042121, 0034120 });
  swat.appendBlock(WORD_WIDTH, 0, { 0, 0000000, 0000400, 0161700, 0010400, 0170400, 0010400, 0010441, 0170301 });
  return swat;
}

bool SwatTitle::isOn(const FrameBuffer& frame) {
  return ScreenImages(frame).shows(image(), false);
}
