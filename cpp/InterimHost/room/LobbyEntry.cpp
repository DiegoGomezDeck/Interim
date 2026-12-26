#include "LobbyEntry.hpp"

#include "LobbyIcons.hpp"


const std::string LobbyEntry::NO_COMMAND = "";

LobbyEntry::LobbyEntry(const Room& room, const std::vector<NamedSnapshot>& ready) :
  _filters(),
  _text(SearchedText::folded(room.name() + "\n" + room.description())),
  _commands(),
  _commandTexts()
{
  if (room.featured()) {
    _filters.push_back(LobbyIcon::highlights());
  }
  _filters.push_back(LobbyIcon::all());
  if (!room.entry().empty()) {
    _filters.push_back(LobbyIcon::encyclopedia());
  }
  const std::vector<LobbyIcon> icons = LobbyIcons::of(room, ready);
  _filters.insert(_filters.end(), icons.begin(), icons.end());
  for (int machine = 0; machine < room.size(); machine++) {
    for (const RunCommand& command : room.machine(machine).run().commands()) {
      _commands.push_back(command.label());
      _commandTexts.push_back(SearchedText::folded(command.label() + "\n" + command.text()));
    }
  }
}

bool LobbyEntry::isIn(const std::string& filter) const {
  for (const LobbyIcon& icon : _filters) {
    if (icon.name() == filter) {
      return true;
    }
  }
  return false;
}

bool LobbyEntry::has(const SearchedText& searched) const {
  for (const std::string& word : searched.wordsMissingIn(_text)) {
    if (commandWith(word) == NO_COMMAND) {
      return false;
    }
  }
  return true;
}

std::string LobbyEntry::commandWith(const SearchedText& searched) const {
  const std::vector<std::string> missing = searched.wordsMissingIn(_text);
  return missing.empty() ? NO_COMMAND : commandWith(missing.front());
}

std::string LobbyEntry::commandWith(const std::string& word) const {
  for (size_t index = 0; index < _commands.size(); index++) {
    if (_commandTexts[index].find(word) != std::string::npos) {
      return _commands[index];
    }
  }
  return NO_COMMAND;
}
