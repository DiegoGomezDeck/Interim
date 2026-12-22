#include "PinchGesture.hpp"


PinchGesture::PinchGesture() :
  _turned(false)
{
}

void PinchGesture::began() {
  _turned = false;
}

PinchTurn PinchGesture::changed(double scale) {
  if (_turned || (scale < APART_SCALE && scale > TOGETHER_SCALE)) {
    return PinchTurn::NONE;
  }
  _turned = true;
  return scale > 1 ? PinchTurn::APART : PinchTurn::TOGETHER;
}
