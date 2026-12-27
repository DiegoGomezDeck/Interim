#include "ActivityDrive.hpp"


ActivityDrive::ActivityDrive(const std::string& name, const std::vector<MarkedRun>& lamps, const std::string& place) :
  _name(name),
  _lamps(lamps),
  _place(place)
{
}

const std::string& ActivityDrive::name() const {
  return _name;
}

const std::vector<MarkedRun>& ActivityDrive::lamps() const {
  return _lamps;
}

const std::string& ActivityDrive::place() const {
  return _place;
}

bool ActivityDrive::operator==(const ActivityDrive& other) const {
  return _name == other._name && _lamps == other._lamps && _place == other._place;
}
