#include "QuotedNames.hpp"

#include "SharedConversions.hpp"


std::string QuotedNames::listed(const std::vector<std::string>& names) {
  const int   size   = SharedConversions::toInt(names.size());
  std::string listed = "";
  for (int index = 0; index < size; index++) {
    listed += separatorBefore(index, size) + "\"" + names[SharedConversions::toIndex(index)] + "\"";
  }
  return listed;
}

std::string QuotedNames::separatorBefore(int index, int size) {
  if (index == 0) {
    return "";
  }
  return index == size - 1 ? " or " : ", ";
}
