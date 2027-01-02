#include "MuNumber.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


static const int OCTAL = 8;

int MuNumber::valueOf(const std::string& text) {
  if (text.empty() || text.find_first_not_of("01234567") != std::string::npos) {
    throw std::invalid_argument(text + " is not an octal number");
  }
  int value = 0;
  for (const char digit : text) {
    value = value * OCTAL + (digit - '0');
    if (value > Word16::ALL_ONES) {
      throw std::invalid_argument(text + " does not fit in a word");
    }
  }
  return value;
}
