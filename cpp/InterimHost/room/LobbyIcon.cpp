#include "LobbyIcon.hpp"


LobbyIcon::LobbyIcon(const std::string& name, const std::string& title) :
  _name(name),
  _title(title)
{
}

LobbyIcon LobbyIcon::highlights() {
  return LobbyIcon("highlights", "Highlights");
}

LobbyIcon LobbyIcon::all() {
  return LobbyIcon("all", "All");
}

LobbyIcon LobbyIcon::ready() {
  return LobbyIcon("ready", "Ready to use");
}

LobbyIcon LobbyIcon::encyclopedia() {
  return LobbyIcon("encyclopedia", "Encyclopedia");
}

LobbyIcon LobbyIcon::of(const RunTopic& topic) {
  return LobbyIcon(topic.name(), topic.title());
}

LobbyIcon LobbyIcon::sound() {
  return LobbyIcon("sound", "Sound");
}

LobbyIcon LobbyIcon::printer() {
  return LobbyIcon("printer", "Printer");
}

const std::string& LobbyIcon::name() const {
  return _name;
}

const std::string& LobbyIcon::title() const {
  return _title;
}
