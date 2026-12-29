#include "LobbySelection.hpp"

#include "RunTopic.hpp"
#include "SharedConversions.hpp"


LobbySelection::LobbySelection(const std::vector<LobbyEntry>& entries) :
  _entries(entries),
  _chosen(LobbyIcon::highlights().name()),
  _searched("")
{
  if (!hasEntriesIn(_chosen)) {
    _chosen = LobbyIcon::all().name();
  }
}

std::vector<LobbyIcon> LobbySelection::everyFilter() {
  std::vector<LobbyIcon> every = { LobbyIcon::highlights(), LobbyIcon::all(), LobbyIcon::ready(), LobbyIcon::encyclopedia() };
  for (const RunTopic& topic : RunTopic::all()) {
    every.push_back(LobbyIcon::of(topic));
  }
  every.push_back(LobbyIcon::sound());
  every.push_back(LobbyIcon::printer());
  return every;
}

std::vector<LobbyIcon> LobbySelection::filters() const {
  std::vector<LobbyIcon> filters;
  for (const LobbyIcon& filter : everyFilter()) {
    if (hasEntriesIn(filter.name())) {
      filters.push_back(filter);
    }
  }
  return filters;
}

bool LobbySelection::hasEntriesIn(const std::string& filter) const {
  for (const LobbyEntry& entry : _entries) {
    if (entry.isIn(filter)) {
      return true;
    }
  }
  return false;
}

std::string LobbySelection::filter() const {
  const bool searchesBeyondTheHighlights = !_searched.isEmpty() && _chosen == LobbyIcon::highlights().name();
  return searchesBeyondTheHighlights ? LobbyIcon::all().name() : _chosen;
}

void LobbySelection::choose(const std::string& filter) {
  _chosen = filter;
  if (_chosen == LobbyIcon::highlights().name()) {
    search("");
  }
}

const std::string& LobbySelection::text() const {
  return _searched.text();
}

void LobbySelection::search(const std::string& text) {
  _searched = SearchedText(text);
}

const LobbyEntry& LobbySelection::entry(int index) const {
  return _entries.at(SharedConversions::toIndex(index));
}

bool LobbySelection::shows(int index) const {
  return entry(index).isIn(filter()) && entry(index).has(_searched);
}

std::string LobbySelection::commandFoundIn(int index) const {
  return entry(index).commandWith(_searched);
}
