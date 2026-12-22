#include "HostAddress.hpp"

#include "SharedConversions.hpp"


const std::string HostAddress::OCTAL_DIGITS = "01234567";
const std::string HostAddress::FIRST_TEXT   = "1";
const std::string HostAddress::LAST_TEXT    = "375";
const int         HostAddress::DIGITS       = 3;
const int         HostAddress::RADIX        = 8;
const int         HostAddress::FIRST        = 01;
const int         HostAddress::LAST         = 0375;

bool HostAddress::isHostAddress(const std::string& text) {
  if (text.empty() || SharedConversions::toInt(text.size()) > DIGITS || text.find_first_not_of(OCTAL_DIGITS) != std::string::npos) {
    return false;
  }
  const int address = of(text);
  return address >= FIRST && address <= LAST;
}

int HostAddress::of(const std::string& text) {
  return std::stoi(text, NULL, RADIX);
}

std::string HostAddress::textOf(int address) {
  std::string text = "";
  int         left = address;
  while (left > 0) {
    text = OCTAL_DIGITS.substr(SharedConversions::toIndex(left % RADIX), 1) + text;
    left = left / RADIX;
  }
  return text;
}

std::string HostAddress::complaintAbout(const std::string& said) {
  return said + ": it is the Alto's Ethernet host address in octal, \"" + FIRST_TEXT + "\" to \"" + LAST_TEXT + "\"";
}
