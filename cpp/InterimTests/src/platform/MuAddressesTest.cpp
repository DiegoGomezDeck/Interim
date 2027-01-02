#include "doctest.h"

#include "microassembler/mu/MuAddresses.hpp"

#include <stdexcept>


TEST_CASE("MuAddresses places a microinstruction at the address of its label, or at the lowest free one") {
  MuAddresses addresses;
  addresses.predefine("!1,2,A,B");
  CHECK(addresses.place("") == 2);
  CHECK(addresses.place("B") == 1);
  CHECK(addresses.place("C") == 3);
  CHECK(addresses.addressOf("A") == 0);
  CHECK(addresses.addressOf("C") == 3);
}

TEST_CASE("MuAddresses ends the block of a predefinition at an address with the bits of n") {
  MuAddresses addresses;
  addresses.predefine("!17,2,A,B");
  addresses.predefine("!1,1,C");
  addresses.predefine("!7,2,D,E");
  CHECK(addresses.addressOf("A") == 016);
  CHECK(addresses.addressOf("B") == 017);
  CHECK(addresses.addressOf("C") == 1);
  CHECK(addresses.addressOf("D") == 6);
  CHECK(addresses.addressOf("E") == 7);
}

TEST_CASE("MuAddresses looks for a block whose addresses are all free, and leaves those with no name to other microinstructions") {
  MuAddresses addresses;
  addresses.predefine("!3,4,A,,C");
  CHECK(addresses.place("") == 1);
  addresses.predefine("!1,2,,D");
  CHECK(addresses.addressOf("D") == 5);
  CHECK(addresses.place("") == 3);
  CHECK(addresses.place("") == 4);
}

TEST_CASE("MuAddresses gives the names of a predefinition by masks to successive addresses under the first mask, as in the examples of the manual") {
  MuAddresses addresses;
  addresses.predefineUnderMasks("%360,377,17,L0,L1,L2");
  CHECK(addresses.addressOf("L0") == 017);
  CHECK(addresses.addressOf("L1") == 037);
  CHECK(addresses.addressOf("L2") == 057);
  addresses.predefineUnderMasks("%1,1,0,X0,X1");
  CHECK(addresses.addressOf("X0") == 0);
  CHECK(addresses.addressOf("X1") == 1);
  addresses.predefineUnderMasks("%5,7,0,A,B,C,D");
  CHECK(addresses.addressOf("A") == 010);
  CHECK(addresses.addressOf("B") == 011);
  CHECK(addresses.addressOf("C") == 014);
  CHECK(addresses.addressOf("D") == 015);
}

TEST_CASE("MuAddresses goes on past the first mask when its names do not fit under it") {
  MuAddresses addresses;
  addresses.predefineUnderMasks("%7,1777,776,RU776,RU777,RU1000");
  CHECK(addresses.addressOf("RU777") == 0777);
  CHECK(addresses.addressOf("RU1000") == 01000);
}

TEST_CASE("MuAddresses refuses names too late, too many or twice, and more microinstructions than the memory has") {
  MuAddresses addresses;
  addresses.mention("GONE");
  CHECK_THROWS_WITH(addresses.predefine("!0,1,GONE"), "GONE is named before its predefinition");
  CHECK_THROWS_WITH(addresses.predefine("!1,2,A,B,C"), "more names than places for them");
  CHECK_THROWS_WITH(addresses.predefine("!1,2"), "an address predefinition with no names");
  CHECK_THROWS_WITH(addresses.addressOf("GONE"), "no microinstruction is GONE");
  addresses.predefine("!1,2,D,E,,");
  addresses.place("D");
  CHECK_THROWS_WITH(addresses.place("D"), "two microinstructions are D");
  CHECK_THROWS_WITH(addresses.predefineUnderMasks("%0,1777,0,F"), "no free addresses for %0,1777,0,F");
  for (int used = 2; used < MuAddresses::COUNT; used++) {
    addresses.place("");
  }
  CHECK_THROWS_WITH(addresses.place(""), "no room for one more microinstruction");
}
