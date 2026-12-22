#include "BackgroundColor.hpp"

#include "SharedConversions.hpp"


const std::string BackgroundColor::HEXADECIMAL_DIGITS = "0123456789abcdefABCDEF";
const int         BackgroundColor::LENGTH             = 7;
const int         BackgroundColor::DIGITS             = 2;
const int         BackgroundColor::RADIX              = 16;
const int         BackgroundColor::RED                = 1;
const int         BackgroundColor::GREEN              = 3;
const int         BackgroundColor::BLUE               = 5;
const std::string BackgroundColor::BLACK              = "#000000";

bool BackgroundColor::isBackgroundColor(const std::string& text) {
  return SharedConversions::toInt(text.size()) == LENGTH && text[0] == MARK && text.substr(1).find_first_not_of(HEXADECIMAL_DIGITS) == std::string::npos;
}

std::string BackgroundColor::complaintAbout(const std::string& said) {
  return said + ": it is a color written \"#rrggbb\", in hexadecimal";
}

BackgroundColor::BackgroundColor(const std::string& text) :
  _text(text)
{
}

int BackgroundColor::red() const {
  return componentAt(RED);
}

int BackgroundColor::green() const {
  return componentAt(GREEN);
}

int BackgroundColor::blue() const {
  return componentAt(BLUE);
}

int BackgroundColor::componentAt(int position) const {
  return std::stoi(_text.substr(SharedConversions::toIndex(position), DIGITS), NULL, RADIX);
}
