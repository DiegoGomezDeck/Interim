#include "doctest.h"

#include "filesystem/AltoTime.hpp"

#include <string>


static const int SECONDS_PER_DAY = 24 * 60 * 60;

static AltoTime timeOf(int seconds) {
  return AltoTime((unsigned short) (seconds >> 16), (unsigned short) (seconds & 0xFFFF));
}

TEST_CASE("AltoTime counts the seconds since midnight, January 1, 1901, the time standard of the Alto OS manual, high word first") {
  CHECK(timeOf(1).iso8601()                     == "1901-01-01T00:00:01");
  CHECK(timeOf(SECONDS_PER_DAY - 1).iso8601()   == "1901-01-01T23:59:59");
  CHECK(timeOf(365 * SECONDS_PER_DAY).iso8601() == "1902-01-01T00:00:00");
}

TEST_CASE("AltoTime counts February 29 in leap years") {
  const int daysBeforeFebruary29Of1904 = 3 * 365 + 31 + 28;
  CHECK(timeOf(daysBeforeFebruary29Of1904 * SECONDS_PER_DAY).iso8601()       == "1904-02-29T00:00:00");
  CHECK(timeOf((daysBeforeFebruary29Of1904 + 1) * SECONDS_PER_DAY).iso8601() == "1904-03-01T00:00:00");
}

TEST_CASE("AltoTime reads the written time of aclock.run on games.dsk as the Executive shows it, 15-Feb-88 16:22:13, beyond the 31 bits of a signed int") {
  CHECK(AltoTime(0xA3E0, 0x69B5).iso8601() == "1988-02-15T16:22:13");
}

TEST_CASE("AltoTime reads the largest time two words hold") {
  CHECK(AltoTime(0xFFFF, 0xFFFF).iso8601() == "2037-02-06T06:28:15");
}

TEST_CASE("AltoTime tells a time of 0, never set, from a set one") {
  CHECK_FALSE(AltoTime(0, 0).isSet());
  CHECK(AltoTime(0, 1).isSet());
  CHECK(AltoTime(1, 0).isSet());
}
