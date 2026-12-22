#include "doctest.h"

#include "KeyValues.hpp"


TEST_CASE("KeyValues gives the WebDriver key value of a key code") {
  CHECK(KeyValues::of("KeyH") == "h");
  CHECK(KeyValues::of("Digit9") == "9");
  CHECK(KeyValues::of("Space") == " ");
  CHECK(KeyValues::of("Slash") == "/");
  CHECK(KeyValues::of("Quote") == "'");
  CHECK(KeyValues::of("BracketLeft") == "[");
  CHECK(KeyValues::of("Shift") == "\xEE\x80\x88");
  CHECK(KeyValues::of("ArrowLeft") == "\xEE\x80\x92");
  CHECK(KeyValues::of("ArrowDown") == "\xEE\x80\x95");
  CHECK(KeyValues::of("Control") == "\xEE\x80\x89");
  CHECK(KeyValues::of("Meta") == "\xEE\x80\xBD");
}

TEST_CASE("KeyValues gives for Enter the WebDriver Return, whose code is Enter, and not the WebDriver Enter, whose code is NumpadEnter") {
  CHECK(KeyValues::of("Enter") == "\xEE\x80\x86");
}

TEST_CASE("KeyValues refuses a key code it does not know") {
  CHECK_THROWS_WITH(KeyValues::of("F13"), "no WebDriver key for F13");
}

TEST_CASE("KeyValues refuses the key code of a letter or a digit that is none") {
  CHECK_THROWS_WITH(KeyValues::of("Key-"), "no WebDriver key for Key-");
  CHECK_THROWS_WITH(KeyValues::of("Keya"), "no WebDriver key for Keya");
  CHECK_THROWS_WITH(KeyValues::of("DigitA"), "no WebDriver key for DigitA");
}
