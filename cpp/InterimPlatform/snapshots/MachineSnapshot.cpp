#include "MachineSnapshot.hpp"

#include "files/Deflater.hpp"
#include "files/Inflater.hpp"
#include "session/SystemName.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshots/CompressedSnapshot.hpp"


static const std::string HARDWARE     = "hardware";
static const std::string STATE        = "state";
static const std::string PROMS        = "PROMs";
static const std::string DISPLAY      = "display";
static const std::string FRAME_BUFFER = "frame buffer";

MachineSnapshot::MachineSnapshot(const MachineHardware& hardware, const InterimSession& session) :
  _blocks(),
  _hardware(hardware)
{
  _blocks.add(HARDWARE, CompressedSnapshot::savedBy(hardware));
  _blocks.add(STATE, CompressedSnapshot::savedBy(session));
}

MachineSnapshot::MachineSnapshot(const std::vector<unsigned char>& bytes) :
  _blocks(bytes),
  _hardware(hardwareIn(_blocks))
{
}

MachineHardware MachineSnapshot::hardwareIn(const NamedBlocks& blocks) {
  const std::unique_ptr<Snapshot> snapshot = CompressedSnapshot::snapshotIn(blocks.at(HARDWARE));
  SnapshotReader                  reader(snapshot.get());
  return MachineHardware(&reader);
}

std::string MachineSnapshot::nameOf(DiskUnit unit) {
  return unit == DiskUnit::DP0 ? "drive 0" : "drive 1";
}

std::string MachineSnapshot::nameOfTrident(int drive) {
  return "Trident drive " + std::to_string(drive);
}

void MachineSnapshot::addPack(DiskUnit unit, const DiskPackFile& pack) {
  _blocks.add(nameOf(unit), Deflater::compressed(pack.bytes()));
}

void MachineSnapshot::addTridentPack(int drive, const TridentPackFile& pack) {
  Deflater image;
  pack.addTo(&image);
  _blocks.add(nameOfTrident(drive), image.finish());
}

void MachineSnapshot::addPROMs(const KeptPROMs& proms) {
  _blocks.add(PROMS, Deflater::compressed(proms.bytes()));
}

bool MachineSnapshot::hasPROMs() const {
  return _blocks.has(PROMS);
}

KeptPROMs MachineSnapshot::promsOr(const PROMImages& installed) const {
  return hasPROMs() ? KeptPROMs(Inflater::inflated(_blocks.at(PROMS))) : KeptPROMs(SystemName::named(_hardware.systemName()), installed);
}

const MachineHardware& MachineSnapshot::hardware() const {
  return _hardware;
}

std::unique_ptr<DiskPackFile> MachineSnapshot::pack(DiskUnit unit) const {
  if (!_blocks.has(nameOf(unit))) {
    return nullptr;
  }
  return std::make_unique<DiskPackFile>(Inflater::inflated(_blocks.at(nameOf(unit))));
}

std::unique_ptr<TridentPackFile> MachineSnapshot::tridentPack(int drive) const {
  const std::string name = nameOfTrident(drive);
  if (!_blocks.has(name)) {
    return nullptr;
  }
  Inflater image(_blocks.at(name));
  return std::make_unique<TridentPackFile>(_hardware.tridentGeometry(drive), &image, name);
}

std::unique_ptr<FrameBuffer> MachineSnapshot::screen() const {
  const std::unique_ptr<Snapshot> state  = CompressedSnapshot::snapshotIn(_blocks.at(STATE));
  std::unique_ptr<FrameBuffer>    screen = std::make_unique<FrameBuffer>();
  SnapshotReader                  reader(state.get());
  reader.openSection(DISPLAY);
  reader.openSection(FRAME_BUFFER);
  screen->restoreFrom(&reader);
  return screen;
}

void MachineSnapshot::restore(InterimSession* session) const {
  const std::unique_ptr<Snapshot> state = CompressedSnapshot::snapshotIn(_blocks.at(STATE));
  SnapshotReader                  reader(state.get());
  session->restoreFrom(&reader);
}

std::vector<unsigned char> MachineSnapshot::bytes() const {
  return _blocks.bytes();
}
