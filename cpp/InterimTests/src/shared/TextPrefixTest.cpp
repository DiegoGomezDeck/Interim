#include "doctest.h"

#include "TextPrefix.hpp"


TEST_CASE("TextPrefix gives a text up to where something was found in it, and the whole text where it was not") {
  const std::string file = "games.snapshot";
  CHECK(TextPrefix::upTo(file, file.find('.')) == "games");
  CHECK(TextPrefix::upTo(file, file.find('/')) == file);
  CHECK(TextPrefix::upTo("", file.find('/')) == "");
}
