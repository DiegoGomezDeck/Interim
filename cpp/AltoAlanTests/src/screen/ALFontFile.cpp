#include "ALFontFile.hpp"

#include <fstream>
#include <iterator>
#include <vector>


ALFont ALFontFile::read(const std::string& path) {
  std::ifstream                    file(path, std::ios::binary);
  const std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  std::vector<unsigned short>      words;
  for (size_t at = 0; at + 1 < bytes.size(); at += 2) {
    words.push_back((unsigned short) ((bytes[at] << BYTE_BITS) | bytes[at + 1]));
  }
  return ALFont(words);
}
