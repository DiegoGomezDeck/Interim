#include "doctest.h"

#include "HostAddress.hpp"

#include <string>


TEST_CASE("HostAddress reads the octal digits of an Ethernet host address the backplane can wire, 1 to 375B") {
  CHECK(HostAddress::isHostAddress("1"));
  CHECK(HostAddress::isHostAddress("042"));
  CHECK(HostAddress::isHostAddress("375"));
  CHECK(HostAddress::of("1") == 01);
  CHECK(HostAddress::of("042") == 042);
  CHECK(HostAddress::of("375") == 0375);
}

TEST_CASE("HostAddress refuses what is not octal, longer than three digits, or kept for broadcast (0), diagnostics (376B) and booting (377B) (manual 7.1)") {
  CHECK_FALSE(HostAddress::isHostAddress(""));
  CHECK_FALSE(HostAddress::isHostAddress("0"));
  CHECK_FALSE(HostAddress::isHostAddress("376"));
  CHECK_FALSE(HostAddress::isHostAddress("377"));
  CHECK_FALSE(HostAddress::isHostAddress("8"));
  CHECK_FALSE(HostAddress::isHostAddress("0101"));
  CHECK_FALSE(HostAddress::isHostAddress("-1"));
  CHECK_FALSE(HostAddress::isHostAddress("1#"));
}

TEST_CASE("HostAddress says what it reads, in the words RunJSON refuses a hostAddress with") {
  CHECK(HostAddress::complaintAbout("\"400\"") == "\"400\": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"");
}
