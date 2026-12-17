#include "Octal.hpp"


std::string Octal::text(int value) {
  if (value < RADIX) {
    return digit(value);
  }
  return text(value / RADIX) + digit(value % RADIX);
}

std::string Octal::digit(int value) {
  return std::to_string(value);
}
