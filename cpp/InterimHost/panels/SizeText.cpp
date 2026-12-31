#include "SizeText.hpp"


static const std::string LARGER         = "Larger";
static const std::string SMALLER        = "Smaller";
static const std::string MAKE_IT_LARGER = "Make this Alto larger";
static const std::string SHOW_ALONE     = "Show only this Alto";
static const std::string SHOW_THE_ROOM  = "Show the room again";
static const std::string SHOW_EVERY_ONE = "Show every Alto as large as the others";

std::string SizeText::larger() {
  return LARGER;
}

std::string SizeText::smaller() {
  return SMALLER;
}

std::string SizeText::largerWhen(bool isTheLargest) {
  return isTheLargest ? SHOW_ALONE : MAKE_IT_LARGER;
}

std::string SizeText::smallerWhen(bool isAlone) {
  return isAlone ? SHOW_THE_ROOM : SHOW_EVERY_ONE;
}
