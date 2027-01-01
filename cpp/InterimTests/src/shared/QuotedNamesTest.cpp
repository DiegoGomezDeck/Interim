#include "doctest.h"

#include "QuotedNames.hpp"


TEST_CASE("QuotedNames lists names as a problem quotes the ones it accepts") {
  CHECK(QuotedNames::listed({}) == "");
  CHECK(QuotedNames::listed({ "BS" }) == "\"BS\"");
  CHECK(QuotedNames::listed({ "BS", "QUOTE" }) == "\"BS\" or \"QUOTE\"");
  CHECK(QuotedNames::listed({ "BS", "QUOTE", "COMMA" }) == "\"BS\", \"QUOTE\" or \"COMMA\"");
}
