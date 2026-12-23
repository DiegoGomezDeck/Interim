#include "FlagJSON.hpp"

#include <stdexcept>


bool FlagJSON::read(const std::string& owner, const FlatJSONObject& object, const std::string& key) {
  if (!object.has(key)) {
    return false;
  }
  if (!object.isBoolean(key)) {
    throw std::invalid_argument(owner + " says " + key + " " + object.said(key) + ": it is true or false");
  }
  return object.flag(key);
}
