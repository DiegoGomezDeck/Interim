#include "RightAlignedDigits.hpp"


const std::string RightAlignedDigits::FIGURE_SPACE = "\u2007";

std::string RightAlignedDigits::of(const std::string& digits, size_t digitsWide) {
  std::string text;
  for (size_t place = digits.size(); place < digitsWide; place++) {
    text += FIGURE_SPACE;
  }
  return text + digits;
}
