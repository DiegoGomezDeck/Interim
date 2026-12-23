#ifndef LobbyEntry_hpp
#define LobbyEntry_hpp

#include "LobbyIcon.hpp"
#include "NamedSnapshot.hpp"
#include "Room.hpp"
#include "SearchedText.hpp"

#include <string>
#include <vector>


class LobbyEntry {
private:
  static const std::string NO_COMMAND;

  std::vector<LobbyIcon>   _filters;
  std::string              _text;
  std::vector<std::string> _commands;
  std::vector<std::string> _commandTexts;

  std::string commandWith(const std::string& word) const;

public:
  LobbyEntry(const Room& room, const std::vector<NamedSnapshot>& ready);

  bool isIn(const std::string& filter) const;

  bool has(const SearchedText& searched) const;

  std::string commandWith(const SearchedText& searched) const;

};


#endif
