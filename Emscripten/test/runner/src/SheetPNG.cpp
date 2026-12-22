#include "SheetPNG.hpp"

#include <zlib.h>


std::string SheetPNG::chunk(const std::string& type, const std::string& data) {
  const auto bigEnd32 = [](unsigned long value) {
    return std::string({ static_cast<char>((value >> 24) & 0xFF), static_cast<char>((value >> 16) & 0xFF), static_cast<char>((value >> 8) & 0xFF), static_cast<char>(value & 0xFF) });
  };
  const std::string typed = type + data;
  const uLong       crc   = crc32(0L, reinterpret_cast<const Bytef*>(typed.data()), static_cast<uInt>(typed.size()));
  return bigEnd32(data.size()) + typed + bigEnd32(crc);
}

std::string SheetPNG::bytes() {
  const size_t width  = 3;
  const size_t height = 64;
  std::string  header(13, '\0');
  header[3] = static_cast<char>(width);
  header[7] = static_cast<char>(height);
  header[8] = 1;
  std::string rows(height * 2, static_cast<char>(0xFF));
  for (size_t row = 0; row < height; row++) {
    rows[row * 2] = 0;
  }
  rows[(height - 1) * 2 + 1] = 0x7F;
  uLongf      size = compressBound(static_cast<uLong>(rows.size()));
  std::string deflated(size, '\0');
  compress(reinterpret_cast<Bytef*>(&deflated[0]), &size, reinterpret_cast<const Bytef*>(rows.data()), static_cast<uLong>(rows.size()));
  deflated.resize(size);
  return std::string("\x89PNG\r\n\x1A\n", 8) + chunk("IHDR", header) + chunk("IDAT", deflated) + chunk("IEND", "");
}

JSON SheetPNG::byteList() {
  JSON list = JSON::array({});
  for (const char byte : bytes()) {
    list.add(static_cast<int>(static_cast<unsigned char>(byte)));
  }
  return list;
}
