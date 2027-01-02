#include "ModernJSON.hpp"

#include "SharedConversions.hpp"

#include <stdexcept>


const std::string ModernJSON::MODERN      = "modern";
const std::string ModernJSON::NO_LABEL    = "";
const std::string ModernJSON::LABEL_START = "Modern, ";
const std::string ModernJSON::DIGITS      = "0123456789";

std::string ModernJSON::readLabel(const std::string& owner, const FlatJSONObject& object) {
  if (!object.has(MODERN)) {
    return NO_LABEL;
  }
  if (!object.hasText(MODERN) || !isAYear(object.text(MODERN))) {
    throw std::invalid_argument(owner + " says " + MODERN + " " + object.said(MODERN) + ": it is the year its program was written, as \"2026\"");
  }
  return LABEL_START + object.text(MODERN);
}

bool ModernJSON::isAYear(const std::string& text) {
  return SharedConversions::toInt(text.size()) == DIGITS_OF_A_YEAR && text.find_first_not_of(DIGITS) == std::string::npos;
}
