#include "doctest.h"

#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/AltoFile.hpp"
#include "filesystem/DiskAddress.hpp"


static const int PAGE_BYTES = 512;
static const int LEADER_VDA = 100;

TEST_CASE("AltoFile counts the bytes of its data pages, the pages after the leader page, as the Alto OS manual (Disks & Bfs) says: full pages of 512 bytes, then the last page's byte count") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  const int       lastPageBytes = 300;
  builder.chainPages({LEADER_VDA, 101, 205, 102}, lastPageBytes);
  CHECK(AltoFile(&pack, DiskAddress::fromVDA(LEADER_VDA)).length() == 2 * PAGE_BYTES + lastPageBytes);
}

TEST_CASE("AltoFile has no bytes when its only data page is empty") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.chainPages({LEADER_VDA, 101}, 0);
  CHECK(AltoFile(&pack, DiskAddress::fromVDA(LEADER_VDA)).length() == 0);
}

TEST_CASE("AltoFile has no bytes when it has only its leader page") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.chainPages({LEADER_VDA}, PAGE_BYTES);
  CHECK(AltoFile(&pack, DiskAddress::fromVDA(LEADER_VDA)).length() == 0);
}

TEST_CASE("AltoFile gives its leader page") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.writeLeader(LEADER_VDA, "Sys.Boot", 0xA3E0, 0x69B5);
  const AltoFile file(&pack, DiskAddress::fromVDA(LEADER_VDA));
  CHECK(file.leaderPage().nameLength()        == 8);
  CHECK(file.leaderPage().written().iso8601() == "1988-02-15T16:22:13Z");
}
