#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/TridentPackFake.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentDrive.hpp"


static const int ONE_TRACK_SEEK_CYCLES  = 35280;
static const int TEN_TRACKS_SEEK_CYCLES = 50685;

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

TEST_CASE("TridentDrive gives every Trident sector a header of 2 words, a label of 10 and data of 1024, as the Trident memo does") {
  CHECK(TridentDrive::wordsOf(DiskRecord::HEADER) == 2);
  CHECK(TridentDrive::wordsOf(DiskRecord::LABEL)  == 10);
  CHECK(TridentDrive::wordsOf(DiskRecord::DATA)   == 1024);
}

static long long cyclesToSeekAThirdOfTheWay(const PackGeometry& geometry) {
  Scheduler       scheduler;
  TridentPackFake pack(geometry);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setCylinder(271);
  while (drive.isNotReady()) {
    scheduler.cycle();
  }
  return scheduler.cycles();
}

TEST_CASE("TridentDrive seeks in the time of its model, the T-80's or the T-300's, which its pack tells: a third of the way takes 29.3 ms on a T-80 and 31.8 ms on a T-300") {
  CHECK(cyclesToSeekAThirdOfTheWay(PackGeometry::T80)  == 172520);
  CHECK(cyclesToSeekAThirdOfTheWay(PackGeometry::T300) == 187186);
}

TEST_CASE("TridentDrive without a pack is neither on line nor ready") {
  Scheduler          scheduler;
  const TridentDrive drive(&scheduler);
  CHECK_FALSE(drive.isLoaded());
  CHECK(drive.isNotOnline());
  CHECK(drive.isNotReady());
}

TEST_CASE("TridentDrive with a pack is on line and ready at cylinder 0, head 0, with no Device Check and no Head Overflow") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  CHECK(drive.isLoaded());
  CHECK_FALSE(drive.isNotOnline());
  CHECK_FALSE(drive.isNotReady());
  CHECK(drive.cylinder() == 0);
  CHECK(drive.head()     == 0);
  CHECK_FALSE(drive.hasDeviceCheck());
  CHECK_FALSE(drive.hasHeadOverflow());
}

TEST_CASE("TridentDrive is not ready while it seeks the cylinder Set Cylinder gives, and reaches it when its seek time has passed") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setCylinder(1);
  CHECK(drive.isNotReady());
  run(scheduler, ONE_TRACK_SEEK_CYCLES - 1);
  CHECK(drive.isNotReady());
  CHECK(drive.cylinder() == 0);
  scheduler.cycle();
  CHECK_FALSE(drive.isNotReady());
  CHECK(drive.cylinder() == 1);
  CHECK_FALSE(drive.hasDeviceCheck());
}

TEST_CASE("TridentDrive stays ready when Set Cylinder gives the cylinder it is on, as ContrAlto 2 takes no time for such a seek") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setCylinder(0);
  CHECK_FALSE(drive.isNotReady());
}

TEST_CASE("TridentDrive raises Device Check and does not seek on a Set Cylinder past its last cylinder, 814") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setCylinder(815);
  CHECK(drive.hasDeviceCheck());
  CHECK_FALSE(drive.isNotReady());
  CHECK(drive.cylinder() == 0);
}

TEST_CASE("TridentDrive raises Device Check on a Set Cylinder while it is not ready: while it seeks, it goes on to the cylinder it was seeking; with no pack, it stays where it is") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    seeking(&scheduler);
  TridentDrive    empty(&scheduler);
  seeking.connectEvents();
  empty.connectEvents();
  seeking.loadPack(&pack);
  seeking.setCylinder(1);
  seeking.setCylinder(10);
  CHECK(seeking.hasDeviceCheck());
  run(scheduler, ONE_TRACK_SEEK_CYCLES);
  CHECK(seeking.cylinder() == 1);
  CHECK_FALSE(seeking.isNotReady());
  empty.setCylinder(1);
  CHECK(empty.hasDeviceCheck());
  CHECK(empty.cylinder() == 0);
}

TEST_CASE("TridentDrive selects the head Set Head gives, and raises Head Overflow and Device Check for a head the pack lacks, which is how TFS tells a T-80 from a T-300: head 5 overflows a T-80, not a T-300") {
  Scheduler       scheduler;
  TridentPackFake t80(PackGeometry::T80);
  TridentPackFake t300(PackGeometry::T300);
  TridentDrive    t80Drive(&scheduler);
  TridentDrive    t300Drive(&scheduler);
  t80Drive.connectEvents();
  t300Drive.connectEvents();
  t80Drive.loadPack(&t80);
  t300Drive.loadPack(&t300);
  t80Drive.setHead(4);
  CHECK(t80Drive.head() == 4);
  CHECK_FALSE(t80Drive.hasHeadOverflow());
  t80Drive.setHead(5);
  CHECK(t80Drive.head() == 4);
  CHECK(t80Drive.hasHeadOverflow());
  CHECK(t80Drive.hasDeviceCheck());
  t300Drive.setHead(5);
  CHECK(t300Drive.head() == 5);
  CHECK_FALSE(t300Drive.hasHeadOverflow());
  t300Drive.setHead(19);
  CHECK(t300Drive.hasHeadOverflow());
  CHECK(t300Drive.hasDeviceCheck());
}

TEST_CASE("TridentDrive raises Device Check on a Set Head with no pack") {
  Scheduler    scheduler;
  TridentDrive drive(&scheduler);
  drive.connectEvents();
  drive.setHead(0);
  CHECK(drive.hasDeviceCheck());
  CHECK_FALSE(drive.hasHeadOverflow());
}

TEST_CASE("TridentDrive's Head Advance selects the next head, and past the last head raises Head Overflow and Device Check") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setHead(3);
  drive.advanceHead();
  CHECK(drive.head() == 4);
  CHECK_FALSE(drive.hasHeadOverflow());
  drive.advanceHead();
  CHECK(drive.head() == 4);
  CHECK(drive.hasHeadOverflow());
  CHECK(drive.hasDeviceCheck());
}

TEST_CASE("TridentDrive's Device Check Reset clears Device Check") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setCylinder(815);
  drive.resetDeviceCheck();
  CHECK_FALSE(drive.hasDeviceCheck());
}

TEST_CASE("TridentDrive's Rezero selects head 0, clears Device Check and seeks cylinder 0, not ready until the seek ends") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setCylinder(10);
  run(scheduler, TEN_TRACKS_SEEK_CYCLES);
  drive.setHead(3);
  drive.setCylinder(815);
  drive.rezero();
  CHECK(drive.head() == 0);
  CHECK_FALSE(drive.hasDeviceCheck());
  CHECK(drive.isNotReady());
  run(scheduler, TEN_TRACKS_SEEK_CYCLES - 1);
  CHECK(drive.cylinder() == 10);
  scheduler.cycle();
  CHECK(drive.cylinder() == 0);
  CHECK_FALSE(drive.isNotReady());
}

TEST_CASE("TridentDrive's Head Select raises Device Check with no pack and leaves a loaded drive as it is (ContrAlto 2; T-300 Theory of Operations 3-13 via ContrAlto 2)") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    empty(&scheduler);
  TridentDrive    loaded(&scheduler);
  empty.connectEvents();
  loaded.connectEvents();
  loaded.loadPack(&pack);
  empty.selectHead();
  loaded.selectHead();
  CHECK(empty.hasDeviceCheck());
  CHECK_FALSE(loaded.hasDeviceCheck());
}

TEST_CASE("TridentDrive's Reset Head Register selects head 0") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setHead(3);
  drive.resetHeadRegister();
  CHECK(drive.head() == 0);
}

TEST_CASE("TridentDrive's errors reset clears Head Overflow and Device Check, as the TriCon's RESET 'CLR ERRORS' (TriConBody.mu)") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setHead(5);
  drive.resetErrors();
  CHECK_FALSE(drive.hasHeadOverflow());
  CHECK_FALSE(drive.hasDeviceCheck());
}

TEST_CASE("TridentDrive reads a word of a sector's header, label or data at the cylinder and head it is on") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T300);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  pack.write(0, 7, 3, DiskRecord::LABEL, 9, 0123456);
  drive.setHead(7);
  CHECK(drive.read(3, DiskRecord::LABEL, 9) == 0123456);
  CHECK(drive.read(3, DiskRecord::DATA, 9)  == 0);
}

TEST_CASE("TridentDrive starts a read or a write only when ready, and raises Device Check when not: with no pack or while it seeks (ContrAlto 2; T-300 Theory of Operations via ContrAlto 2)") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T80);
  TridentDrive    empty(&scheduler);
  TridentDrive    seeking(&scheduler);
  TridentDrive    ready(&scheduler);
  empty.connectEvents();
  seeking.connectEvents();
  ready.connectEvents();
  seeking.loadPack(&pack);
  ready.loadPack(&pack);
  seeking.setCylinder(1);
  CHECK_FALSE(empty.startTransfer());
  CHECK_FALSE(seeking.startTransfer());
  CHECK(ready.startTransfer());
  CHECK(empty.hasDeviceCheck());
  CHECK(seeking.hasDeviceCheck());
  CHECK_FALSE(ready.hasDeviceCheck());
}

TEST_CASE("TridentDrive writes a word of a sector's header, label or data at the cylinder and head it is on") {
  Scheduler       scheduler;
  TridentPackFake pack(PackGeometry::T300);
  TridentDrive    drive(&scheduler);
  drive.connectEvents();
  drive.loadPack(&pack);
  drive.setHead(7);
  drive.write(3, DiskRecord::DATA, 1023, 0123456);
  CHECK(pack.read(0, 7, 3, DiskRecord::DATA, 1023) == 0123456);
}

class TridentDriveRig {
public:
  TridentPackFake pack;
  Scheduler       scheduler;
  TridentDrive    drive;

  TridentDriveRig() :
  pack(PackGeometry::T80),
  scheduler(),
  drive(&scheduler)
  {
    drive.connectEvents();
    drive.loadPack(&pack);
    drive.registerEvents(0);
  }

  void saveTo(SnapshotWriter* writer) const {
    scheduler.saveTo(writer);
    drive.saveTo(writer);
  }

  void restoreFrom(SnapshotReader* reader) {
    scheduler.restoreFrom(reader);
    drive.restoreFrom(reader);
  }
};

TEST_CASE("TridentDrive restored from a snapshot with its Scheduler has its cylinder, head, Device Check and Head Overflow as saved, and ends the seek under way when its seek end fires") {
  TridentDriveRig saved;
  TridentDriveRig restored;
  saved.drive.setCylinder(1);
  run(saved.scheduler, ONE_TRACK_SEEK_CYCLES);
  saved.drive.setHead(3);
  saved.drive.setHead(99);
  saved.drive.setCylinder(11);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.drive.cylinder() == 1);
  CHECK(restored.drive.head() == 3);
  CHECK(restored.drive.hasDeviceCheck());
  CHECK(restored.drive.hasHeadOverflow());
  CHECK(restored.drive.isNotReady());
  run(saved.scheduler, TEN_TRACKS_SEEK_CYCLES);
  run(restored.scheduler, TEN_TRACKS_SEEK_CYCLES);
  CHECK(restored.drive.cylinder() == 11);
  CHECK_FALSE(restored.drive.isNotReady());
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}
