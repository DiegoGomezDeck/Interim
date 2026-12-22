#include "KeyCodes.hpp"

#include <cctype>
#include <stdexcept>


const std::map<char, std::string> KeyCodes::NAMED = { { ' ', "Space" }, { '.', "Period" }, { ';', "Semicolon" }, { '/', "Slash" } };

std::string KeyCodes::of(char character) {
  const unsigned char typed = static_cast<unsigned char>(character);
  if (std::isdigit(typed) != 0) {
    return "Digit" + std::string(1, character);
  }
  if (std::isalpha(typed) != 0) {
    return "Key" + std::string(1, static_cast<char>(std::toupper(typed)));
  }
  const auto named = NAMED.find(character);
  if (named == NAMED.end()) {
    throw std::runtime_error("no key code for " + std::string(1, character));
  }
  return named->second;
}

std::vector<std::string> KeyCodes::typing(const std::string& command) {
  std::vector<std::string> codes;
  for (const char character : command) {
    codes.push_back(of(character));
  }
  codes.push_back("Enter");
  return codes;
}
