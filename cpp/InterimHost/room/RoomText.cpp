#include "RoomText.hpp"


std::string RoomText::altos(const Room& room) {
  return std::to_string(room.size()) + " Altos";
}

std::vector<std::string> RoomText::details(const Room& room) {
  std::vector<std::string> details;
  for (int machine = 0; machine < room.size(); machine++) {
    details.push_back(room.machine(machine).label());
  }
  return details;
}

std::string RoomText::help(const Room& room) {
  return room.size() == 1 ? room.machine(0).run().help() : room.help();
}
