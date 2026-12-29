#include "LabelledKey.hpp"


LabelledKey::LabelledKey(AltoKey key, const std::string& label, double width) :
  _key(key),
  _label(label),
  _width(width)
{
}

AltoKey LabelledKey::key() const {
  return _key;
}

const std::string& LabelledKey::label() const {
  return _label;
}

double LabelledKey::width() const {
  return _width;
}
