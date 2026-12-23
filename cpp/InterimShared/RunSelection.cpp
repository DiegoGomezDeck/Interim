#include "RunSelection.hpp"

#include "SharedConversions.hpp"


const std::string RunSelection::SHOW_ALL      = "Show all runs";
const std::string RunSelection::SHOW_FEATURED = "Show featured runs";

RunSelection::RunSelection(const RunCatalogue* catalogue) :
  _catalogue(catalogue),
  _featured(),
  _all(),
  _showsAll(false)
{
  select();
}

void RunSelection::select() {
  for (int index = 0; index < _catalogue->size(); index++) {
    _all.push_back(index);
    if (_catalogue->run(index).featured()) {
      _featured.push_back(index);
    }
  }
  _showsAll = !canToggle();
}

const std::vector<int>& RunSelection::rows() const {
  return _showsAll ? _all : _featured;
}

bool RunSelection::showsAll() const {
  return _showsAll;
}

int RunSelection::size() const {
  return SharedConversions::toInt(rows().size());
}

const Run& RunSelection::run(int row) const {
  return _catalogue->run(catalogueIndex(row));
}

int RunSelection::catalogueIndex(int row) const {
  return rows().at(SharedConversions::toIndex(row));
}

bool RunSelection::canToggle() const {
  return !_featured.empty() && _featured.size() < _all.size();
}

std::string RunSelection::toggleTitle() const {
  return _showsAll ? SHOW_FEATURED : SHOW_ALL + " (" + std::to_string(_all.size()) + ")";
}

void RunSelection::toggle() {
  if (canToggle()) {
    _showsAll = !_showsAll;
  }
}
