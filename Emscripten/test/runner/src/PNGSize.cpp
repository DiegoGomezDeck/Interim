#include "PNGSize.hpp"


const std::string PNGSize::SIGNATURE = std::string("\x89PNG\r\n\x1A\n", 8);

std::string PNGSize::number(const std::string& bytes, size_t at) {
  unsigned long value = 0;
  for (size_t index = at; index < at + 4; index++) {
    value = value * 256 + static_cast<unsigned char>(bytes[index]);
  }
  return std::to_string(value);
}

std::string PNGSize::of(const std::string& bytes) {
  return bytes.size() >= 24 && bytes.compare(0, 8, SIGNATURE) == 0 && bytes.compare(12, 4, "IHDR") == 0 ? number(bytes, 16) + "x" + number(bytes, 20) : "";
}
