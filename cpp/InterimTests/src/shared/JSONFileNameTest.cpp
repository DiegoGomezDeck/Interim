#include "doctest.h"

#include "JSONFileName.hpp"


TEST_CASE("JSONFileName names a run or room file by its file name without .json, as the web launcher's chips and URLs do") {
  CHECK(JSONFileName::nameOf("xmsmall.json") == "xmsmall");
  CHECK(JSONFileName::nameOf("st80-maststlk.json") == "st80-maststlk");
}

TEST_CASE("JSONFileName names a file without .json by its whole file name") {
  CHECK(JSONFileName::nameOf("README") == "README");
}

TEST_CASE("JSONFileName gives the file of a run or room by its name, adding .json") {
  CHECK(JSONFileName::fileOf("xmsmall") == "xmsmall.json");
}
