#include "doctest.h"

#include "Base64.hpp"

#include <string>


TEST_CASE("Base64 decodes the PNG of a screenshot, with or without padding") {
  CHECK(Base64::decoded("iVBORw0KGgo=") == std::string("\x89PNG\r\n\x1A\n", 8));
  CHECK(Base64::decoded("TWFu") == "Man");
  CHECK(Base64::decoded("TWE=") == "Ma");
  CHECK(Base64::decoded("TQ==") == "M");
}

TEST_CASE("Base64 encodes bytes, padded, as the page reads them back with fetch('data:image/png;base64,...')") {
  CHECK(Base64::encoded("Man") == "TWFu");
  CHECK(Base64::encoded("Ma") == "TWE=");
  CHECK(Base64::encoded(std::string("\xFF\x00", 2)) == "/wA=");
}
