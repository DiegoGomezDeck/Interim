#include "RoomText.hpp"


const std::string RoomText::SEPARATOR = " · ";

std::string RoomText::altos(const Room& room) {
  return std::to_string(room.size()) + " Altos";
}

std::string RoomText::details(const Room& room) {
  std::string details = altos(room);
  for (int machine = 0; machine < room.size(); machine++) {
    details += SEPARATOR + room.machine(machine).label();
  }
  return details;
}
