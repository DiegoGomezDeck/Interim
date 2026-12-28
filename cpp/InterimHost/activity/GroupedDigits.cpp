#include "GroupedDigits.hpp"


std::string GroupedDigits::of(int number) {
  const std::string last = std::to_string(number % THOUSAND);
  return number < THOUSAND ? last : of(number / THOUSAND) + "," + std::string(DIGITS - last.size(), '0') + last;
}
