#include "PackText.hpp"


std::string PackText::of(const std::string& pack) {
  std::string text(pack.size(), '\0');
  for (size_t index = 0; index + 1 < pack.size(); index += 2) {
    text[index]     = pack[index + 1];
    text[index + 1] = pack[index];
  }
  return text;
}
