#include "DrawingColors.hpp"


static const int WHOLE   = 100;
static const int UNLIT   = 35;
static const int CHANNEL = 256;

int DrawingColors::unlit(int color) {
  const int red   = color / (CHANNEL * CHANNEL) * UNLIT / WHOLE;
  const int green = color / CHANNEL % CHANNEL * UNLIT / WHOLE;
  const int blue  = color % CHANNEL * UNLIT / WHOLE;
  return (red * CHANNEL + green) * CHANNEL + blue;
}
