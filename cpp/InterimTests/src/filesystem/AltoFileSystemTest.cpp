#include "doctest.h"

#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/AltoFile.hpp"
#include "filesystem/AltoFileSystem.hpp"
#include "filesystem/SysDir.hpp"


static const int SYSDIR_DATA_VDA = 2;
static const int FILE_LEADER_VDA = 100;
static const int PAGE_BYTES      = 512;

TEST_CASE("AltoFileSystem, the Facade of an Alto pack's file system, gives the files of SysDir with their leader pages and lengths") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.writeSysDir(SYSDIR_DATA_VDA, {FILE_LEADER_VDA});
  builder.chainPages({FILE_LEADER_VDA, 101, 102}, 10);
  builder.writeLeader(FILE_LEADER_VDA, "aclock.run", 0xA3E0, 0x69B5);
  const AltoFileSystem fileSystem(&pack);
  SysDir               files = fileSystem.files();
  REQUIRE(files.hasNext());
  const AltoFile file = files.next();
  CHECK(file.leaderPage().written().iso8601() == "1988-02-15T16:22:13Z");
  CHECK(file.length()                         == PAGE_BYTES + 10);
  CHECK_FALSE(files.hasNext());
}
