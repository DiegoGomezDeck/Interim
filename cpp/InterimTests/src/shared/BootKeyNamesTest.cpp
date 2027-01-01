#include "doctest.h"

#include "BootKeyNames.hpp"

#include <set>
#include <string>
#include <vector>


TEST_CASE("BootKeyNames are the 32 keys of the first two words of the keyboard, 177034B and 177035B, the only ones that a boot reads, in the order of their bits (manual 3.3 and figure 6; EtherBootLoader.asm)") {
  const std::vector<std::string> names = BootKeyNames::all();
  CHECK(names.size() == 32);
  CHECK(std::set<std::string>(names.begin(), names.end()).size() == names.size());
  CHECK(BootKeyNames::indexOf("DIGIT_5") == 0);
  CHECK(BootKeyNames::indexOf("BS") == 15);
  CHECK(BootKeyNames::indexOf("DIGIT_3") == 16);
  CHECK(BootKeyNames::indexOf("QUOTE") == 28);
  CHECK(BootKeyNames::indexOf("BLANK_TOP") == 31);
}

TEST_CASE("BootKeyNames tells its names from the others") {
  CHECK(BootKeyNames::isNamed("BS"));
  CHECK_FALSE(BootKeyNames::isNamed("CTRL"));
  CHECK_FALSE(BootKeyNames::isNamed("bs"));
  CHECK_FALSE(BootKeyNames::isNamed(""));
}
