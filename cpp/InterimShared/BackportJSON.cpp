#include "BackportJSON.hpp"

#include <stdexcept>


const std::string BackportJSON::BACKPORT      = "backport";
const std::string BackportJSON::FULL          = "full";
const std::string BackportJSON::PARTIAL       = "partial";
const std::string BackportJSON::NO_LABEL      = "";
const std::string BackportJSON::FULL_LABEL    = "Backport";
const std::string BackportJSON::PARTIAL_LABEL = "Partial backport";

std::string BackportJSON::readLabel(const std::string& owner, const FlatJSONObject& object) {
  if (!object.has(BACKPORT)) {
    return NO_LABEL;
  }
  const std::string said = object.said(BACKPORT);
  if (said != quoted(FULL) && said != quoted(PARTIAL)) {
    throw std::invalid_argument(owner + " says " + BACKPORT + " " + said + ": it is " + quoted(FULL) + " or " + quoted(PARTIAL));
  }
  return said == quoted(FULL) ? FULL_LABEL : PARTIAL_LABEL;
}

std::string BackportJSON::quoted(const std::string& text) {
  return "\"" + text + "\"";
}
