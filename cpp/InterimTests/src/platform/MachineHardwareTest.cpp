#include "doctest.h"

#include "RunJSON.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "snapshots/MachineHardware.hpp"

#include <memory>
#include <string>


static MachineHardware hardwareOf(const std::string& json) {
  return MachineHardware(RunJSON::read("some.json", json));
}

static std::string difference(const std::string& snapshot, const std::string& room) {
  return hardwareOf(snapshot).differenceFrom(hardwareOf(room));
}

TEST_CASE("MachineHardware of an Alto I differs from an Alto II XM's, either way, by its system") {
  const std::string altoI    = "{\"drive0\": null, \"system\": \"Alto I\"}";
  const std::string altoIIXM = "{\"drive0\": null, \"system\": \"Alto II XM\"}";
  CHECK(difference(altoI, altoIIXM) == "is an Alto I, and the room's is an Alto II XM");
  CHECK(difference(altoIIXM, altoI) == "is an Alto II XM, and the room's is an Alto I");
}

TEST_CASE("MachineHardware differs by its control RAM, its host address in octal, its Trident board and its Dover") {
  const std::string plain = "{\"drive0\": null}";
  CHECK(difference("{\"drive0\": null, \"controlRAM\": \"1K\"}", "{\"drive0\": null, \"controlRAM\": \"3K\"}") == "has 1K of control RAM, and the room's has 3K of control RAM");
  CHECK(difference("{\"drive0\": null, \"hostAddress\": \"101\"}", "{\"drive0\": null, \"hostAddress\": \"102\"}") == "has host address 101, and the room's has host address 102");
  CHECK(difference(plain, "{\"drive0\": null, \"trident0\": \"blank T-80\"}") == "has no Trident board, and the room's has a Trident board");
  CHECK(difference("{\"drive0\": null, \"printer\": \"dover\"}", plain) == "has a Dover printer, and the room's has no Dover printer");
}

TEST_CASE("MachineHardware differs by the pack in each drive, by its geometry: a Diablo 31, a Diablo 44 (.dsk44), a T-80, a T-300 or none") {
  CHECK(difference("{\"drive0\": \"a.dsk\"}", "{\"drive0\": \"a.dsk44\"}") == "has a Diablo 31 pack in drive 0, and the room's has a Diablo 44 pack in drive 0");
  CHECK(difference("{\"drive0\": \"a.dsk\", \"drive1\": \"b.dsk\"}", "{\"drive0\": \"a.dsk\"}") == "has a Diablo 31 pack in drive 1, and the room's has no pack in drive 1");
  CHECK(difference("{\"drive0\": null, \"trident0\": \"blank T-80\", \"trident1\": \"a.dsk80\"}", "{\"drive0\": null, \"trident0\": \"b.dsk80\", \"trident1\": \"blank T-300\"}") == "has a T-80 pack in Trident drive 1, and the room's has a T-300 pack in Trident drive 1");
}

TEST_CASE("MachineHardware is the same for another name, description, help, screenshot, commands and pack files, which are not hardware") {
  CHECK(difference("{\"drive0\": \"a.dsk\", \"trident7\": \"blank T-300\"}",
                   "{\"name\": \"Another\", \"description\": \"Other\", \"help\": \"More\", \"screenshot\": \"b.png\", \"commands\": [{\"label\": \"Trek\", \"text\": \"trek\\r\"}], \"drive0\": \"disks/b.dsk\", \"trident7\": \"c.dsk300\"}") == "");
}

TEST_CASE("MachineHardware is read from the snapshot it is saved in") {
  const MachineHardware           hardware = hardwareOf("{\"system\": \"Alto I\", \"controlRAM\": \"3K\", \"hostAddress\": \"101\", \"printer\": \"dover\", \"drive0\": \"a.dsk\", \"drive1\": \"b.dsk44\", \"trident0\": \"blank T-80\", \"trident7\": \"blank T-300\"}");
  const std::unique_ptr<Snapshot> snapshot = std::make_unique<Snapshot>();
  SnapshotWriter                  writer(snapshot.get());
  hardware.saveTo(&writer);
  SnapshotReader        reader(snapshot.get());
  const MachineHardware read(&reader);
  CHECK(read.differenceFrom(hardware) == "");
  CHECK(read.hostAddress() == "101");
  CHECK(read.tridentGeometry(0).heads() == PackGeometry::T80.heads());
  CHECK(read.tridentGeometry(7).heads() == PackGeometry::T300.heads());
}
