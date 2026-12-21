#include "doctest.h"

#include "activity/CountingDiskPack.hpp"
#include "activity/DiskActivity.hpp"
#include "disk/DiskRecord.hpp"
#include "fakes/DiskPackFake.hpp"


static const int CYLINDER = 57;
static const int HEAD     = 1;
static const int SECTOR   = 11;
static const int WORD     = 200;

TEST_CASE("CountingDiskPack answers the cylinders of the pack it decorates") {
  const int        diablo31Cylinders = 203;
  DiskPackFake     pack;
  DiskActivity     activity;
  CountingDiskPack counting(&pack, &activity);
  CHECK(counting.geometry().cylinders() == diablo31Cylinders);
  CHECK(activity.wordsRead() == 0);
}

TEST_CASE("CountingDiskPack reads each word from the pack it decorates, at the same address, and counts it as read at its cylinder, head and sector") {
  DiskPackFake     pack;
  DiskActivity     activity;
  CountingDiskPack counting(&pack, &activity);
  CHECK(counting.read(CYLINDER, HEAD, SECTOR, DiskRecord::DATA, WORD) == DiskPackFake::word(CYLINDER, HEAD, SECTOR, DiskRecord::DATA, WORD));
  CHECK(counting.read(CYLINDER, HEAD, SECTOR, DiskRecord::LABEL, 0) == DiskPackFake::word(CYLINDER, HEAD, SECTOR, DiskRecord::LABEL, 0));
  CHECK(activity.wordsRead() == 2);
  CHECK(activity.wordsWritten() == 0);
  CHECK(activity.cylinder() == CYLINDER);
  CHECK(activity.head() == HEAD);
  CHECK(activity.sector() == SECTOR);
}

TEST_CASE("CountingDiskPack writes each word into the pack it decorates, at the same address, and counts it as written at its cylinder, head and sector") {
  const unsigned short value = 0123456;
  DiskPackFake         pack;
  DiskActivity         activity;
  CountingDiskPack     counting(&pack, &activity);
  counting.write(CYLINDER, HEAD, SECTOR, DiskRecord::HEADER, 1, value);
  CHECK(pack.read(CYLINDER, HEAD, SECTOR, DiskRecord::HEADER, 1) == value);
  CHECK(activity.wordsWritten() == 1);
  CHECK(activity.wordsRead() == 0);
  CHECK(activity.cylinder() == CYLINDER);
  CHECK(activity.head() == HEAD);
  CHECK(activity.sector() == SECTOR);
}
