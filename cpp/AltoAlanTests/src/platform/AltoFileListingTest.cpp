#include "doctest.h"

#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/AltoFileSystem.hpp"
#include "listing/AltoFileListing.hpp"

#include <sstream>


static const int SYSDIR_DATA_VDA = 2;
static const int PAGE_BYTES      = 512;

TEST_CASE("AltoFileListing writes one line per file of SysDir, in its order, for scripts: name, length in bytes and written time as ISO 8601, separated by commas, which Alto file names cannot hold") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.writeSysDir(SYSDIR_DATA_VDA, {200, 100});
  builder.chainPages({200, 201, 202}, 10);
  builder.writeLeader(200, "aclock.run", 0xA3E0, 0x69B5);
  builder.chainPages({100, 101}, 22);
  builder.writeLeader(100, "Com.cm", 0x0000, 0x000E);
  std::ostringstream out;
  AltoFileListing::write(AltoFileSystem(&pack), out);
  CHECK(out.str() == "aclock.run," + std::to_string(PAGE_BYTES + 10) + ",1988-02-15T16:22:13Z\n"
                     "Com.cm,22,1901-01-01T00:00:14Z\n");
}

TEST_CASE("AltoFileListing leaves the time empty for a file whose written time was never set") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.writeSysDir(SYSDIR_DATA_VDA, {100});
  builder.chainPages({100}, 0);
  builder.writeLeader(100, "Rem.Cm", 0, 0);
  std::ostringstream out;
  AltoFileListing::write(AltoFileSystem(&pack), out);
  CHECK(out.str() == "Rem.Cm,0,\n");
}
