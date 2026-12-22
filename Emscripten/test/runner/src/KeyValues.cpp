#include "KeyValues.hpp"

#include <cctype>
#include <stdexcept>


const std::map<std::string, std::string> KeyValues::NAMED = {
  { "Space", " " },
  { "Period", "." },
  { "Comma", "," },
  { "Slash", "/" },
  { "Semicolon", ";" },
  { "Quote", "'" },
  { "Equal", "=" },
  { "Minus", "-" },
  { "BracketLeft", "[" },
  { "BracketRight", "]" },
  { "Backslash", "\\" },
  { "Backquote", "`" },
  { "Backspace", "\xEE\x80\x83" },
  { "Tab", "\xEE\x80\x84" },
  { "Enter", "\xEE\x80\x86" },
  { "Shift", "\xEE\x80\x88" },
  { "ShiftLeft", "\xEE\x80\x88" },
  { "Control", "\xEE\x80\x89" },
  { "Alt", "\xEE\x80\x8A" },
  { "Escape", "\xEE\x80\x8C" },
  { "ArrowLeft", "\xEE\x80\x92" },
  { "ArrowUp", "\xEE\x80\x93" },
  { "ArrowRight", "\xEE\x80\x94" },
  { "ArrowDown", "\xEE\x80\x95" },
  { "Meta", "\xEE\x80\xBD" }
};

std::string KeyValues::of(const std::string& code) {
  if (code.size() == 4 && code.compare(0, 3, "Key") == 0 && std::isupper(static_cast<unsigned char>(code[3])) != 0) {
    return std::string(1, static_cast<char>(code[3] - 'A' + 'a'));
  }
  if (code.size() == 6 && code.compare(0, 5, "Digit") == 0 && std::isdigit(static_cast<unsigned char>(code[5])) != 0) {
    return code.substr(5);
  }
  const auto named = NAMED.find(code);
  if (named == NAMED.end()) {
    throw std::runtime_error("no WebDriver key for " + code);
  }
  return named->second;
}
