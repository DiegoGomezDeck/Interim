#include "KeyCodes.hpp"

#include <cctype>


const std::map<char, std::string> KeyCodes::NAMED = { { ' ', "Space" }, { '.', "Period" }, { ';', "Semicolon" }, { '/', "Slash" } };

std::vector<std::string> KeyCodes::typing(const std::string& command) {
  std::vector<std::string> codes;
  for (const char character : command) {
    const auto named = NAMED.find(character);
    if (named != NAMED.end()) {
      codes.push_back(named->second);
    }
    else {
      const bool digit = std::isdigit(static_cast<unsigned char>(character)) != 0;
      codes.push_back((digit ? "Digit" : "Key") + std::string(1, static_cast<char>(std::toupper(static_cast<unsigned char>(character)))));
    }
  }
  codes.push_back("Enter");
  return codes;
}
