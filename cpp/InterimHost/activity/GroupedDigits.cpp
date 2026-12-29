#include "GroupedDigits.hpp"


std::string GroupedDigits::of(int number) {
  const std::string last = std::to_string(number % THOUSAND);
  return number < THOUSAND ? last : of(number / THOUSAND) + "," + padded(last);
}

std::string GroupedDigits::padded(const std::string& digits) {
  std::string text;
  for (size_t place = digits.size(); place < DIGITS; place++) {
    text += "0";
  }
  return text + digits;
}
