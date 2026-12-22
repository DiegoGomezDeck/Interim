#include "Credit.hpp"


Credit::Credit(const std::string& name, const std::string& contribution, const std::string& link) :
  _name(name),
  _contribution(contribution),
  _link(link)
{
}

const std::string& Credit::name() const {
  return _name;
}

const std::string& Credit::contribution() const {
  return _contribution;
}

const std::string& Credit::link() const {
  return _link;
}
