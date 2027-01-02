#include "MuNames.hpp"


MuNames::MuNames() :
  _inOrder(),
  _known()
{
}

void MuNames::add(const std::string& name) {
  if (!name.empty() && _known.insert(name).second) {
    _inOrder.push_back(name);
  }
}

void MuNames::add(const std::vector<std::string>& names) {
  for (const std::string& name : names) {
    add(name);
  }
}

const std::vector<std::string>& MuNames::inOrder() const {
  return _inOrder;
}
