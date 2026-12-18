#include "doctest.h"

#include "filesystem/AltoTime.hpp"

#include <string>


static const int SECONDS_PER_DAY = 24 * 60 * 60;

static AltoTime timeOf(int seconds) {
  return AltoTime((unsigned short) (seconds >> 16), (unsigned short) (seconds & 0xFFFF));
}

TEST_CASE("AltoTime counts the seconds since midnight, January 1, 1901, GMT, the Alto Time Standard of E. Taft (1978), high word first, as ISO 8601 in UTC") {
  CHECK(timeOf(1).iso8601()                     == "1901-01-01T00:00:01Z");
  CHECK(timeOf(SECONDS_PER_DAY - 1).iso8601()   == "1901-01-01T23:59:59Z");
  CHECK(timeOf(365 * SECONDS_PER_DAY).iso8601() == "1902-01-01T00:00:00Z");
}

TEST_CASE("AltoTime counts February 29 in leap years") {
  const int daysBeforeFebruary29Of1904 = 3 * 365 + 31 + 28;
  CHECK(timeOf(daysBeforeFebruary29Of1904 * SECONDS_PER_DAY).iso8601()       == "1904-02-29T00:00:00Z");
  CHECK(timeOf((daysBeforeFebruary29Of1904 + 1) * SECONDS_PER_DAY).iso8601() == "1904-03-01T00:00:00Z");
}

TEST_CASE("AltoTime reads the written time of aclock.run on games.dsk, 15-Feb-88 16:22:13 GMT, beyond the 31 bits of a signed int") {
  CHECK(AltoTime(0xA3E0, 0x69B5).iso8601() == "1988-02-15T16:22:13Z");
}

TEST_CASE("AltoTime reads the largest time two words hold") {
  CHECK(AltoTime(0xFFFF, 0xFFFF).iso8601() == "2037-02-06T06:28:15Z");
}

TEST_CASE("AltoTime tells a time of 0, never set, from a set one") {
  CHECK_FALSE(AltoTime(0, 0).isSet());
  CHECK(AltoTime(0, 1).isSet());
  CHECK(AltoTime(1, 0).isSet());
}
