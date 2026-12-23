#ifndef LobbySelection_hpp
#define LobbySelection_hpp

#include "LobbyEntry.hpp"
#include "LobbyIcon.hpp"
#include "SearchedText.hpp"

#include <string>
#include <vector>


class LobbySelection {
private:
  std::vector<LobbyEntry> _entries;
  std::string             _chosen;
  SearchedText            _searched;

  static std::vector<LobbyIcon> everyFilter();

  bool hasEntriesIn(const std::string& filter) const;

  const LobbyEntry& entry(int index) const;

public:
  explicit LobbySelection(const std::vector<LobbyEntry>& entries);

  std::vector<LobbyIcon> filters() const;

  std::string filter() const;

  void choose(const std::string& filter);

  const std::string& text() const;

  void search(const std::string& text);

  bool shows(int index) const;

  std::string commandFoundIn(int index) const;

};


#endif
