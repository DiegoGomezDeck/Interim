#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"
#include "files/PackFileWords.hpp"

#include <vector>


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

class DiskPackCountingLabelReads : public DiskPackFake {
private:
  mutable int _labelReads;

public:
  DiskPackCountingLabelReads() :
  DiskPackFake(),
  _labelReads(0)
  {
  }

  int labelReads() const {
    return _labelReads;
  }

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override {
    if (record == DiskRecord::LABEL) {
      _labelReads++;
    }
    return DiskPackFake::read(cylinder, head, sector, record, word);
  }
};

static int labelReadsOfAFileWithBytes(int bytes) {
  DiskPackCountingLabelReads pack;
  AltoPackBuilder            builder(pack);
  builder.writeSysDir(SYSDIR_DATA_VDA, {FIRST_LEADER_VDA});
  builder.chainPages({FIRST_LEADER_VDA, 101}, bytes);
  builder.writeLeader(FIRST_LEADER_VDA, "first.run", 0, 0);
  CHECK((int) PackFileWords::of(pack, "first.run").size() * 2 == bytes);
  return pack.labelReads();
}

TEST_CASE("PackFileWords goes through the pages of a file for its length once, not once for each word") {
  CHECK(labelReadsOfAFileWithBytes(400) == labelReadsOfAFileWithBytes(2));
}

TEST_CASE("PackFileWords gives no words for a file SysDir does not name") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.writeSysDir(SYSDIR_DATA_VDA, {FIRST_LEADER_VDA});
  builder.chainPages({FIRST_LEADER_VDA, 101}, 2);
  builder.writeLeader(FIRST_LEADER_VDA, "first.run", 0, 0);
  CHECK(PackFileWords::of(pack, "other.run").empty());
}

TEST_CASE("PackFileWords leaves out a file that begins past the cylinders of the pack, on the second drive of a disk of two, and finds the next one") {
  DiskPackFake    pack(1);
  AltoPackBuilder builder(pack);
  const int       secondDriveVDA = 24;
  const int       leaderVDA      = 10;
  builder.writeSysDir(SYSDIR_DATA_VDA, {secondDriveVDA, leaderVDA});
  builder.chainPages({secondDriveVDA, 25}, 2);
  builder.writeLeader(secondDriveVDA, "first.run", 0, 0);
  builder.chainPages({leaderVDA, 11}, 2);
  builder.writeLeader(leaderVDA, "other.run", 0, 0);
  builder.writeData(11, 0, FIRST_WORD);
  CHECK(PackFileWords::of(pack, "first.run").empty());
  CHECK(PackFileWords::of(pack, "other.run") == std::vector<unsigned short>({FIRST_WORD}));
}
