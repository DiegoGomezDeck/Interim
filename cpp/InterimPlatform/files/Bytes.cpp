#include "Bytes.hpp"


std::vector<unsigned char> Bytes::ofText(const std::string& text) {
  return std::vector<unsigned char>(text.begin(), text.end());
}

std::string Bytes::textOf(const std::vector<unsigned char>& bytes) {
  return std::string(bytes.begin(), bytes.end());
}

std::vector<unsigned char> Bytes::part(const std::vector<unsigned char>& bytes, size_t first, size_t count) {
  return std::vector<unsigned char>(bytes.begin() + (long) first, bytes.begin() + (long) (first + count));
}
