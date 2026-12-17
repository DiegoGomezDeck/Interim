#include "doctest.h"

#include "platform/PROMImageFiles.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>


static std::string writeTemporaryPROM(const std::string& prom, const std::string& bytes) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "AltoAlanTests-PROMImageFiles";
  std::filesystem::create_directories(folder);
  std::ofstream file(folder / prom, std::ios::binary);
  file << bytes;
  return folder.string();
}

TEST_CASE("PROMImageFiles reads each byte of the file named after the PROM, in its folder") {
  const std::string    folder = writeTemporaryPROM("U99", std::string("\x0A\x05\xF3", 3));
  const PROMImageFiles proms(folder);
  CHECK(proms.read("U99", 0) == 0x0Au);
  CHECK(proms.read("U99", 1) == 0x05u);
  CHECK(proms.read("U99", 2) == 0xF3u);
}

TEST_CASE("PROMImageFiles sizes a PROM by the length of its file") {
  const std::string    folder = writeTemporaryPROM("U98", std::string(5, '\x0F'));
  const PROMImageFiles proms(folder);
  CHECK(proms.size("U98") == 5);
}

TEST_CASE("PROMImageFiles refuses a PROM without a file") {
  const std::string    folder = writeTemporaryPROM("U97", std::string(1, '\x0F'));
  const PROMImageFiles proms(folder);
  CHECK_THROWS_AS(proms.size("U96"), std::runtime_error);
}
