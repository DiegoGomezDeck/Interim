#include "doctest.h"

#include "activity/CountingTridentPack.hpp"
#include "activity/DiskActivity.hpp"
#include "disk/DiskRecord.hpp"
#include "fakes/TridentPackFake.hpp"
#include "trident/TridentGeometry.hpp"


static const int            CYLINDER = 614;
static const int            HEAD     = 4;
static const int            SECTOR   = 7;
static const int            WORD     = 1000;
static const unsigned short VALUE    = 0123456;

TEST_CASE("CountingTridentPack answers the geometry of the Trident pack it decorates") {
  TridentPackFake     pack(TridentGeometry::T300);
  DiskActivity        activity;
  CountingTridentPack counting(&pack, &activity);
  CHECK(counting.geometry().heads() == TridentGeometry::T300.heads());
  CHECK(activity.wordsRead() == 0);
}

TEST_CASE("CountingTridentPack reads each word from the Trident pack it decorates, at the same address, and counts it as read at its cylinder, head and sector") {
  TridentPackFake     pack(TridentGeometry::T300);
  DiskActivity        activity;
  CountingTridentPack counting(&pack, &activity);
  pack.write(CYLINDER, HEAD, SECTOR, DiskRecord::DATA, WORD, VALUE);
  CHECK(counting.read(CYLINDER, HEAD, SECTOR, DiskRecord::DATA, WORD) == VALUE);
  CHECK(activity.wordsRead() == 1);
  CHECK(activity.wordsWritten() == 0);
  CHECK(activity.cylinder() == CYLINDER);
  CHECK(activity.head() == HEAD);
  CHECK(activity.sector() == SECTOR);
}

TEST_CASE("CountingTridentPack writes each word into the Trident pack it decorates, at the same address, and counts it as written at its cylinder, head and sector") {
  TridentPackFake     pack(TridentGeometry::T300);
  DiskActivity        activity;
  CountingTridentPack counting(&pack, &activity);
  counting.write(CYLINDER, HEAD, SECTOR, DiskRecord::LABEL, 1, VALUE);
  CHECK(pack.read(CYLINDER, HEAD, SECTOR, DiskRecord::LABEL, 1) == VALUE);
  CHECK(activity.wordsWritten() == 1);
  CHECK(activity.wordsRead() == 0);
  CHECK(activity.cylinder() == CYLINDER);
  CHECK(activity.head() == HEAD);
  CHECK(activity.sector() == SECTOR);
}
