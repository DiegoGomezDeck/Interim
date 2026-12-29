#include "RoomText.hpp"


std::string RoomText::altos(const Room& room) {
  return std::to_string(room.size()) + " Altos";
}

std::string RoomText::help(const Room& room) {
  return room.size() == 1 ? room.machine(0).run().help() : room.help();
}
