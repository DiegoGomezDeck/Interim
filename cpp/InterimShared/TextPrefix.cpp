#include "TextPrefix.hpp"


std::string TextPrefix::upTo(const std::string& text, size_t end) {
  return end == std::string::npos ? text : text.substr(0, end);
}
