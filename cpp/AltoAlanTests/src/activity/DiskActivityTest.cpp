#include "doctest.h"

#include "activity/DiskActivity.hpp"


static const int CYLINDER = 10;
static const int HEAD     = 1;
static const int SECTOR   = 4;

TEST_CASE("DiskActivity starts with no words read or written, no cylinder changes, and no cylinder, head or sector known") {
  const int          unknown = DiskActivity::UNKNOWN;
  const DiskActivity activity;
  CHECK(activity.wordsRead() == 0);
  CHECK(activity.wordsWritten() == 0);
  CHECK(activity.cylinderChanges() == 0);
  CHECK(activity.cylinder() == unknown);
  CHECK(activity.head() == unknown);
  CHECK(activity.sector() == unknown);
}

TEST_CASE("DiskActivity counts the words read and written, and keeps the cylinder, head and sector of the last one") {
  const int    otherHead   = 0;
  const int    otherSector = 3;
  DiskActivity activity;
  activity.readWord(CYLINDER, otherHead, otherSector);
  activity.readWord(CYLINDER, otherHead, otherSector);
  activity.wroteWord(CYLINDER, HEAD, SECTOR);
  CHECK(activity.wordsRead() == 2);
  CHECK(activity.wordsWritten() == 1);
  CHECK(activity.cylinder() == CYLINDER);
  CHECK(activity.head() == HEAD);
  CHECK(activity.sector() == SECTOR);
}

TEST_CASE("DiskActivity counts each change of cylinder between words, as a seek steps the Diablo's heads one cylinder at a time and the drive reads the sector under them at each") {
  DiskActivity activity;
  activity.readWord(CYLINDER, HEAD, SECTOR);
  activity.readWord(CYLINDER + 1, HEAD, SECTOR);
  activity.readWord(CYLINDER + 2, HEAD, SECTOR);
  activity.wroteWord(CYLINDER + 2, HEAD, SECTOR);
  activity.readWord(CYLINDER + 1, HEAD, SECTOR);
  CHECK(activity.cylinderChanges() == 3);
}

TEST_CASE("DiskActivity forgets the words and cylinder changes it counted when cleared, and keeps where the heads are") {
  DiskActivity activity;
  activity.readWord(CYLINDER - 1, HEAD, SECTOR);
  activity.wroteWord(CYLINDER, HEAD, SECTOR);
  activity.clear();
  CHECK(activity.wordsRead() == 0);
  CHECK(activity.wordsWritten() == 0);
  CHECK(activity.cylinderChanges() == 0);
  CHECK(activity.cylinder() == CYLINDER);
  CHECK(activity.head() == HEAD);
  CHECK(activity.sector() == SECTOR);
  activity.readWord(CYLINDER + 1, HEAD, SECTOR);
  CHECK(activity.cylinderChanges() == 1);
}
