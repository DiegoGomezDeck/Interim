#include "doctest.h"

#include "disk/DiskAddress.hpp"


TEST_CASE("DiskAddress reads a real disk address (RDA) as the Alto hardware manual lays it out: sector in bits 0-3, cylinder in bits 4-12, head in bit 13") {
  const unsigned short rda     = 0xB0A4;
  const DiskAddress    address = DiskAddress::fromRDA(rda);
  CHECK(address.sector()   == 0xB);
  CHECK(address.cylinder() == 0x14);
  CHECK(address.head()     == 1);
}

TEST_CASE("DiskAddress numbers the pages of a Diablo pack as the virtual disk address (VDA) of the Alto file system: 24 per cylinder, 12 per head") {
  const int cylinder = 20;
  const int head     = 1;
  const int sector   = 11;
  CHECK(DiskAddress(cylinder, head, sector).vda() == cylinder * 24 + head * 12 + sector);
  CHECK(DiskAddress(0, 0, 1).vda()                == 1);
}

TEST_CASE("DiskAddress finds the cylinder, head and sector of a virtual disk address") {
  const DiskAddress address = DiskAddress::fromVDA(20 * 24 + 12 + 11);
  CHECK(address.cylinder() == 20);
  CHECK(address.head()     == 1);
  CHECK(address.sector()   == 11);
}

TEST_CASE("DiskAddress tells the virtual disk address of a cylinder, head and sector with no address made for it") {
  const int cylinder = 20;
  const int head     = 1;
  const int sector   = 11;
  CHECK(DiskAddress::vdaOf(cylinder, head, sector) == cylinder * 24 + head * 12 + sector);
}

TEST_CASE("DiskAddress tells the cylinder and head of a real disk address with no address made for it, as the controller asks for them in every disk command") {
  const unsigned short rda = 0xB0A4;
  CHECK(DiskAddress::cylinderOf(rda) == 0x14);
  CHECK(DiskAddress::headOf(rda)     == 1);
}
