#include "AloneText.hpp"


static const std::string SHOW_ALONE    = "Show only this Alto";
static const std::string SHOW_THE_ROOM = "Show the room again";
static const std::string ALONE         = "Alone";
static const std::string ROOM          = "Room";

std::string AloneText::offeredWhen(bool isAlone) {
  return isAlone ? SHOW_THE_ROOM : SHOW_ALONE;
}

std::string AloneText::tileWhen(bool isAlone) {
  return isAlone ? ROOM : ALONE;
}
