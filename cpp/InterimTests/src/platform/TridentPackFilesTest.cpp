#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "files/TridentPackFiles.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <stddef.h>
#include <string>
#include <vector>


static const size_t T80_IMAGE_BYTES = 76063950;

TEST_CASE("TridentPackFiles makes the packs of a run's Trident drives: a blank pack of its geometry for a blank name, none for an empty drive") {
  const TridentPackFiles packs({"blank T-80", "", "blank T-300", "", "", "", "", ""});
  REQUIRE(packs.drives() == 8);
  REQUIRE(packs.pack(0)  != nullptr);
  REQUIRE(packs.pack(2)  != nullptr);
  CHECK(packs.pack(0)->geometry().heads() == 5);
  CHECK(packs.pack(1)                     == nullptr);
  CHECK(packs.pack(2)->geometry().heads() == 19);
  CHECK(packs.pack(7)                     == nullptr);
}

TEST_CASE("TridentPackFiles has no pack in any drive of a run with no Trident") {
  const TridentPackFiles packs(std::vector<std::string>{});
  CHECK(packs.pack(0) == nullptr);
}

TEST_CASE("TridentPackFiles reads the image a drive's path names, and refuses a missing one") {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "InterimTests-TridentPackFiles";
  const std::string           path   = (folder / "first-word.dsk80").string();
  std::string                 bytes(T80_IMAGE_BYTES, '\0');
  bytes[2] = '\x07';
  std::filesystem::create_directories(folder);
  std::ofstream(path, std::ios::binary) << bytes;
  const TridentPackFiles packs({"", path});
  REQUIRE(packs.pack(1) != nullptr);
  CHECK(packs.pack(1)->read(0, 0, 0, DiskRecord::HEADER, 0) == 7);
  CHECK_THROWS_AS(TridentPackFiles({"/nonexistent/Interim/missing.dsk300"}), std::runtime_error);
}
