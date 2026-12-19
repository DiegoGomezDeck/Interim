#include "doctest.h"

#include "acceptance/PackFileWords.hpp"
#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"

#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const int            SYSDIR_DATA_VDA  = 2;
static const int            FIRST_LEADER_VDA = 100;
static const int            OTHER_LEADER_VDA = 200;
static const unsigned short FIRST_WORD       = 0123456;
static const unsigned short SECOND_WORD      = 054321;

TEST_CASE("PackFileWords gives the data words of the file SysDir names, the pages after its leader page, up to its length") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.writeSysDir(SYSDIR_DATA_VDA, {FIRST_LEADER_VDA, OTHER_LEADER_VDA});
  builder.chainPages({FIRST_LEADER_VDA, 101}, 2);
  builder.writeLeader(FIRST_LEADER_VDA, "first.run", 0, 0);
  builder.writeData(101, 0, 1);
  builder.chainPages({OTHER_LEADER_VDA, 201}, 4);
  builder.writeLeader(OTHER_LEADER_VDA, "other.run", 0, 0);
  builder.writeData(201, 0, FIRST_WORD);
  builder.writeData(201, 1, SECOND_WORD);
  CHECK(PackFileWords::of(pack, "other.run") == std::vector<unsigned short>({FIRST_WORD, SECOND_WORD}));
}

TEST_CASE("PackFileWords gives no words for a file SysDir does not name") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.writeSysDir(SYSDIR_DATA_VDA, {FIRST_LEADER_VDA});
  builder.chainPages({FIRST_LEADER_VDA, 101}, 2);
  builder.writeLeader(FIRST_LEADER_VDA, "first.run", 0, 0);
  CHECK(PackFileWords::of(pack, "other.run").empty());
}

TEST_SUITE_END();
