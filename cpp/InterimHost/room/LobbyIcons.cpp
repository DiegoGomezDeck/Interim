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
  if (anyOf(room, hasSound)) {
    icons.push_back(LobbyIcon::sound());
  }
  if (anyOf(room, hasPrinter)) {
    icons.push_back(LobbyIcon::printer());
  }
  return icons;
}

bool LobbyIcons::hasSound(const Run& run) {
  return run.hasLoudspeaker() || run.playsAudioDAC();
}

bool LobbyIcons::hasPrinter(const Run& run) {
  return run.printsOnDover();
}

bool LobbyIcons::anyOf(const Room& room, bool (*has)(const Run& run)) {
  for (int machine = 0; machine < room.size(); machine++) {
    if (has(room.machine(machine).run())) {
      return true;
    }
  }
  return false;
}
