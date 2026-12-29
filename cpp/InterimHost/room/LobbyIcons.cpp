#include "LobbyIcons.hpp"


std::vector<LobbyIcon> LobbyIcons::of(const Room& room, const std::vector<NamedSnapshot>& ready) {
  std::vector<LobbyIcon> icons;
  if (!ready.empty()) {
    icons.push_back(LobbyIcon::ready());
  }
  for (const RunTopic& topic : RunTopic::all()) {
    if (room.isAbout(topic.name())) {
      icons.push_back(LobbyIcon::of(topic));
    }
  }
  if (room.hasSound()) {
    icons.push_back(LobbyIcon::sound());
  }
  if (hasPrinter(room)) {
    icons.push_back(LobbyIcon::printer());
  }
  return icons;
}

bool LobbyIcons::hasPrinter(const Room& room) {
  for (int machine = 0; machine < room.size(); machine++) {
    if (room.machine(machine).run().prints()) {
      return true;
    }
  }
  return false;
}
