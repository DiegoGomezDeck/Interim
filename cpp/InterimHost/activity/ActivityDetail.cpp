#include "ActivityDetail.hpp"


ActivityDetail::ActivityDetail(const std::string& name, const std::string& value) :
  _name(name),
  _value(value)
{
}

const std::string& ActivityDetail::name() const {
  return _name;
}

const std::string& ActivityDetail::value() const {
  return _value;
}

bool ActivityDetail::operator==(const ActivityDetail& other) const {
  return _name == other._name && _value == other._value;
}
