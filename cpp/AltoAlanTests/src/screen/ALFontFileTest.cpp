#include "doctest.h"

#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <filesystem>
#include <fstream>
#include <string>


static std::string writeTemporaryFont(const std::string& name, const std::string& bytes) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "AltoAlanTests-ALFontFile";
  std::filesystem::create_directories(folder);
  const std::filesystem::path path = folder / name;
  std::ofstream file(path, std::ios::binary);
  file << bytes;
  return path.string();
}

TEST_CASE("ALFontFile reads an .AL font file as the Alto stores words, high byte first") {
  const std::string bytes("\x01\x02\x80\x0C", 4);
  const ALFont      font = ALFontFile::read(writeTemporaryFont("height-0402.al", bytes));
  CHECK(font.height() == 0402);
}
