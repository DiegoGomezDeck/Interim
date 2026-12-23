#include "LobbyIcon.hpp"


LobbyIcon::LobbyIcon(const std::string& name, const std::string& title) :
  _name(name),
  _title(title)
{
}

LobbyIcon LobbyIcon::ready() {
  return LobbyIcon("ready", "Ready to use");
}

LobbyIcon LobbyIcon::smalltalk() {
  return LobbyIcon("smalltalk", "Smalltalk");
}

LobbyIcon LobbyIcon::games() {
  return LobbyIcon("games", "Games");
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
