#include "ActivityGroup.hpp"


ActivityGroup::ActivityGroup(const std::string& name, int percent) :
  _name(name),
  _percent(percent)
{
}

const std::string& ActivityGroup::name() const {
  return _name;
}

int ActivityGroup::percent() const {
  return _percent;
}

bool ActivityGroup::operator==(const ActivityGroup& other) const {
  return _name == other._name && _percent == other._percent;
}
