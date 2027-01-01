#include "BootKeyNames.hpp"

#include "SharedConversions.hpp"


std::vector<std::string> BootKeyNames::all() {
  return {
    "DIGIT_5", "DIGIT_4", "DIGIT_6", "E", "DIGIT_7", "D", "U", "V", "DIGIT_0", "K", "MINUS", "P", "SLASH", "BACKSLASH", "LF", "BS",
    "DIGIT_3", "DIGIT_2", "W", "Q", "S", "A", "DIGIT_9", "I", "X", "O", "L", "COMMA", "QUOTE", "RIGHT_BRACKET", "BLANK_MIDDLE", "BLANK_TOP"
  };
}

int BootKeyNames::indexOf(const std::string& name) {
  const std::vector<std::string> names = all();
  for (int index = 0; index < SharedConversions::toInt(names.size()); index++) {
    if (names[SharedConversions::toIndex(index)] == name) {
      return index;
    }
  }
  return NOT_NAMED;
}

bool BootKeyNames::isNamed(const std::string& name) {
  return indexOf(name) != NOT_NAMED;
}
