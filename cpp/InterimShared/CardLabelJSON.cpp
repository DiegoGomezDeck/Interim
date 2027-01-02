#include "CardLabelJSON.hpp"

#include "BackportJSON.hpp"
#include "ModernJSON.hpp"

#include <stdexcept>


std::string CardLabelJSON::read(const std::string& owner, const FlatJSONObject& object) {
  const std::string backport = BackportJSON::readLabel(owner, object);
  const std::string modern   = ModernJSON::readLabel(owner, object);
  if (!backport.empty() && !modern.empty()) {
    throw std::invalid_argument(owner + " says both backport and modern: a program is one or the other");
  }
  return modern.empty() ? backport : modern;
}
