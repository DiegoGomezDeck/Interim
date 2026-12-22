#include "Base64.hpp"


const std::string Base64::ALPHABET = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

std::string Base64::decoded(const std::string& text) {
  std::string  bytes;
  unsigned int bits  = 0;
  int          count = 0;
  for (const char character : text) {
    const size_t value = ALPHABET.find(character);
    if (value == std::string::npos) {
      continue;
    }
    bits   = (bits << 6) | static_cast<unsigned int>(value);
    count += 6;
    if (count >= 8) {
      count -= 8;
      bytes += static_cast<char>((bits >> count) & 0xFFu);
    }
  }
  return bytes;
}

std::string Base64::encoded(const std::string& bytes) {
  std::string text;
  for (size_t at = 0; at < bytes.size(); at += 3) {
    const size_t       left   = bytes.size() - at;
    const unsigned int first  = static_cast<unsigned char>(bytes[at]);
    const unsigned int second = left > 1 ? static_cast<unsigned char>(bytes[at + 1]) : 0u;
    const unsigned int third  = left > 2 ? static_cast<unsigned char>(bytes[at + 2]) : 0u;
    const unsigned int group  = (first << 16) | (second << 8) | third;
    text += ALPHABET[(group >> 18) & 0x3Fu];
    text += ALPHABET[(group >> 12) & 0x3Fu];
    text += left > 1 ? ALPHABET[(group >> 6) & 0x3Fu] : PADDING;
    text += left > 2 ? ALPHABET[group & 0x3Fu] : PADDING;
  }
  return text;
}
