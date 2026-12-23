#include "NamedSnapshot.hpp"

#include "RestrictedPath.hpp"


NamedSnapshot::NamedSnapshot(const std::string& label, const std::string& file, const std::string& help) :
  _label(label),
  _file(file),
  _help(help)
{
}

NamedSnapshot::NamedSnapshot(const NamedSnapshot& other) :
  _label(other._label),
  _file(other._file),
  _help(other._help)
{
}

const std::string& NamedSnapshot::label() const {
  return _label;
}

const std::string& NamedSnapshot::file() const {
  return _file;
}

const std::string& NamedSnapshot::help() const {
  return _help;
}

std::string NamedSnapshot::fileIn(const std::string& restricted) const {
  return RestrictedPath::in(restricted, _file);
}
