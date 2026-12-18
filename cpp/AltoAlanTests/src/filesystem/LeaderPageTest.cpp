#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/DiskAddress.hpp"
#include "filesystem/LeaderPage.hpp"

#include <string>


static const int CREATED_HIGH = 0;
static const int CREATED_LOW  = 1;
static const int WRITTEN_HIGH = 2;
static const int WRITTEN_LOW  = 3;
static const int NAME         = 6;

static void writeName(DiskPackFake& pack, const DiskAddress& address, const std::string& bcplBytes) {
  for (size_t index = 0; index < bcplBytes.size(); index += 2) {
    const int high = (unsigned char) bcplBytes[index];
    const int low  = index + 1 < bcplBytes.size() ? (unsigned char) bcplBytes[index + 1] : 0;
    pack.write(address.cylinder(), address.head(), address.sector(), DiskRecord::DATA, NAME + (int) index / 2, (unsigned short) (high << 8 | low));
  }
}

static std::string nameOf(const LeaderPage& leader) {
  std::string name;
  for (int index = 0; index < leader.nameLength(); index++) {
    name += (char) leader.nameCharacter(index);
  }
  return name;
}

TEST_CASE("LeaderPage reads the created time of a file from words 0 and 1 of its leader page, as the structure LD of AltoFileSys.D lays it out") {
  DiskPackFake      pack;
  const DiskAddress address(3, 1, 7);
  pack.write(3, 1, 7, DiskRecord::DATA, CREATED_HIGH, 0x1C6B);
  pack.write(3, 1, 7, DiskRecord::DATA, CREATED_LOW, 0x9833);
  CHECK(LeaderPage(&pack, address).created().iso8601() == "1916-02-10T16:09:23Z");
}

TEST_CASE("LeaderPage reads the written time of a file from words 2 and 3 of its leader page, as the structure LD of AltoFileSys.D lays it out") {
  DiskPackFake      pack;
  const DiskAddress address(3, 1, 7);
  pack.write(3, 1, 7, DiskRecord::DATA, WRITTEN_HIGH, 0xA3E0);
  pack.write(3, 1, 7, DiskRecord::DATA, WRITTEN_LOW, 0x69B5);
  CHECK(LeaderPage(&pack, address).written().iso8601() == "1988-02-15T16:22:13Z");
}

TEST_CASE("LeaderPage reads the name of a file from the BCPL string at word 6 of its leader page, a length byte, then the characters, high byte first, without the final dot the Alto OS stores") {
  DiskPackFake      pack;
  const DiskAddress address(3, 1, 7);
  writeName(pack, address, std::string("\x0E") + "Executive.Run.");
  CHECK(nameOf(LeaderPage(&pack, address)) == "Executive.Run");
}

TEST_CASE("LeaderPage keeps a name that does not end in a dot whole") {
  DiskPackFake      pack;
  const DiskAddress address(3, 1, 7);
  writeName(pack, address, std::string("\x05") + "Games");
  CHECK(nameOf(LeaderPage(&pack, address)) == "Games");
}
