#include "doctest.h"

#include "listing/DskLs.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>


static const int CYLINDER_BYTES = 2 * 12 * 534;

static std::string writeEmptyPack() {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "AltoAlanTests-DskLs";
  std::filesystem::create_directories(folder);
  const std::filesystem::path path = folder / "empty.dsk";
  std::ofstream file(path, std::ios::binary);
  file << std::string(CYLINDER_BYTES, '\0');
  return path.string();
}

TEST_CASE("DskLs lists the files of the pack image it is given on its output, and succeeds") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(DskLs::run({writeEmptyPack()}, out, err) == 0);
  CHECK(out.str() == "");
  CHECK(err.str() == "");
}

TEST_CASE("DskLs tells how to use it, and fails, unless it is given one pack image") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(DskLs::run({}, out, err) != 0);
  CHECK(err.str() == "Usage: ./dsk-ls.sh <pack.dsk>\n");
  CHECK(out.str() == "");
  CHECK(DskLs::run({"a.dsk", "b.dsk"}, out, err) != 0);
}

TEST_CASE("DskLs tells why it cannot read a pack image, and fails") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(DskLs::run({"/nonexistent/AltoAlan/missing.dsk"}, out, err) != 0);
  CHECK(err.str() == "dsk-ls: no disk pack image file /nonexistent/AltoAlan/missing.dsk\n");
  CHECK(out.str() == "");
}
