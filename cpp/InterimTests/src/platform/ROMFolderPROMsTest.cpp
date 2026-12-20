#include "doctest.h"

#include "files/ROMFolderPROMs.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>


static const std::filesystem::path ROM_FOLDER = std::filesystem::temp_directory_path() / "InterimTests-ROMFolderPROMs";

static void writePROM(const std::filesystem::path& folder, const std::string& prom, const std::string& bytes) {
  std::filesystem::create_directories(folder);
  std::ofstream file(folder / prom, std::ios::binary);
  file << bytes;
}

TEST_CASE("ROMFolderPROMs reads a system's PROMs from its folder in ContrAlto 2's ROM folder, and the dispatch PROMs both systems share from the ROM folder") {
  writePROM(ROM_FOLDER / "AltoII", "U55", std::string("\x0A\x05", 2));
  writePROM(ROM_FOLDER, "ACSOURCE.NEW", std::string("\xF3\x01\x02", 3));
  const ROMFolderPROMs proms(ROM_FOLDER.string(), "AltoII");
  CHECK(proms.read("U55", 1) == 0x05u);
  CHECK(proms.size("U55") == 2);
  CHECK(proms.read("ACSOURCE.NEW", 0) == 0xF3u);
  CHECK(proms.size("ACSOURCE.NEW") == 3);
}

TEST_CASE("ROMFolderPROMs refuses a PROM in neither folder") {
  writePROM(ROM_FOLDER / "AltoI", "U99", std::string(1, '\x0F'));
  const ROMFolderPROMs proms(ROM_FOLDER.string(), "AltoI");
  CHECK_THROWS_WITH_AS(proms.size("U98"), ("no PROM image file " + ROM_FOLDER.string() + "/U98").c_str(), std::runtime_error);
}
