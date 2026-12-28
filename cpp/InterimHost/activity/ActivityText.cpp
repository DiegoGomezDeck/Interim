#include "ActivityText.hpp"


static const std::string OFF  = "The Alto is off.";
static const std::string NOTE = "In each frame. An emulator aid: a real Alto has no such lamps.";

std::string ActivityText::off() {
  return OFF;
}

std::string ActivityText::note() {
  return NOTE;
}
