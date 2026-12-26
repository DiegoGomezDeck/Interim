#include "MachineSnapshot.hpp"

#include "dover/PrintedPage.hpp"
#include "files/Deflater.hpp"
#include "files/Inflater.hpp"
#include "session/SystemName.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshots/CompressedSnapshot.hpp"

#include <stdexcept>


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
  addSheets(session.printTray());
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
  _blocks.remove(changesOf(nameOf(unit)));
  _blocks.add(nameOf(unit), Deflater::compressed(pack.bytes()));
}

void MachineSnapshot::addTridentPack(int drive, const TridentPackFile& pack) {
  Deflater image;
  pack.addTo(&image);
  _blocks.remove(changesOf(nameOfTrident(drive)));
  _blocks.add(nameOfTrident(drive), image.finish());
}

std::string MachineSnapshot::changesOf(const std::string& pack) {
  return pack + " changes";
}

void MachineSnapshot::addChanges(const std::string& pack, const PackChanges& changes) {
  _blocks.remove(pack);
  _blocks.add(changesOf(pack), Deflater::compressed(changes.bytes()));
}

std::unique_ptr<PackChanges> MachineSnapshot::changesIn(const std::string& pack) const {
  if (!_blocks.has(changesOf(pack))) {
    return nullptr;
  }
  return std::make_unique<PackChanges>(Inflater::inflated(_blocks.at(changesOf(pack))));
}

void MachineSnapshot::keepOnlyChangesOf(DiskUnit unit, const DiskPackFile& original) {
  const std::unique_ptr<DiskPackFile> whole = pack(unit);
  if (whole != nullptr && whole->bytes().size() == original.bytes().size()) {
    addChanges(nameOf(unit), PackChanges(original, *whole));
  }
}

void MachineSnapshot::keepOnlyChangesOfTrident(int drive, const TridentPackFile& original) {
  const std::unique_ptr<TridentPackFile> whole = tridentPack(drive);
  if (whole != nullptr && whole->geometry().sectorCount() == original.geometry().sectorCount()) {
    addChanges(nameOfTrident(drive), PackChanges(original, *whole));
  }
}

std::unique_ptr<PackChanges> MachineSnapshot::changesOf(DiskUnit unit) const {
  return changesIn(nameOf(unit));
}

std::unique_ptr<PackChanges> MachineSnapshot::changesOfTrident(int drive) const {
  return changesIn(nameOfTrident(drive));
}

void MachineSnapshot::addPROMs(const KeptPROMs& proms) {
  _blocks.add(PROMS, Deflater::compressed(proms.bytes()));
}

void MachineSnapshot::removePROMs() {
  _blocks.remove(PROMS);
}

bool MachineSnapshot::hasPROMs() const {
  return _blocks.has(PROMS);
}

KeptPROMs MachineSnapshot::promsOr(const PROMImages& installed) const {
  if (hasPROMs()) {
    return KeptPROMs(Inflater::inflated(_blocks.at(PROMS)));
  }
  try {
    return KeptPROMs(SystemName::named(_hardware.systemName()), installed);
  }
  catch (const std::exception&) {
    throw std::runtime_error("the ROMs of the " + _hardware.systemName() + " are not here, and this snapshot does not carry them");
  }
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
  putBackSheets(session);
}

std::string MachineSnapshot::nameOfSheet(int page) {
  return "printed sheet " + std::to_string(page + 1);
}

void MachineSnapshot::addSheets(const PrintTray& tray) {
  for (int page = 0; page < tray.pages(); page++) {
    _blocks.add(nameOfSheet(page), CompressedSnapshot::savedBy(tray.page(page)));
  }
}

void MachineSnapshot::putBackSheets(InterimSession* session) const {
  const std::unique_ptr<PrintedPage> sheet = std::make_unique<PrintedPage>();
  for (int page = 0; _blocks.has(nameOfSheet(page)); page++) {
    const std::unique_ptr<Snapshot> saved = CompressedSnapshot::snapshotIn(_blocks.at(nameOfSheet(page)));
    SnapshotReader                  reader(saved.get());
    sheet->restoreFrom(&reader);
    session->putBackInPrintTray(*sheet);
  }
}

std::vector<unsigned char> MachineSnapshot::bytes() const {
  return _blocks.bytes();
}
