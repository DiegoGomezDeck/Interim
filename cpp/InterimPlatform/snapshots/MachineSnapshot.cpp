#include "MachineSnapshot.hpp"

#include "files/Deflater.hpp"
#include "files/Inflater.hpp"
#include "session/SystemName.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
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
  _blocks.add(HARDWARE, savedBy(hardware));
  _blocks.add(STATE, savedBy(session));
  addSheets(session.printTray());
}

MachineSnapshot::MachineSnapshot(const MachineSnapshot& that) :
  _blocks(that._blocks),
  _hardware(that._hardware)
{
}

MachineSnapshot::MachineSnapshot(const std::vector<unsigned char>& bytes) :
  _blocks(bytes),
  _hardware(hardwareIn(_blocks))
{
}

std::vector<unsigned char> MachineSnapshot::savedBy(const MachineHardware& hardware) {
  const CompressedSnapshot saved;
  SnapshotWriter           writer(saved.snapshot());
  hardware.saveTo(&writer);
  return saved.bytes();
}

std::vector<unsigned char> MachineSnapshot::savedBy(const InterimSession& session) {
  const CompressedSnapshot saved;
  SnapshotWriter           writer(saved.snapshot());
  session.saveTo(&writer);
  return saved.bytes();
}

std::vector<unsigned char> MachineSnapshot::savedBy(const PrintedPage& sheet) {
  const CompressedSnapshot saved;
  SnapshotWriter           writer(saved.snapshot());
  sheet.saveTo(&writer);
  return saved.bytes();
}

MachineHardware MachineSnapshot::hardwareIn(const NamedBlocks& blocks) {
  const CompressedSnapshot saved(blocks.at(HARDWARE));
  SnapshotReader           reader(saved.snapshot());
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

PackChanges MachineSnapshot::changesIn(const std::string& pack) const {
  return PackChanges(Inflater::inflated(_blocks.at(changesOf(pack))));
}

void MachineSnapshot::keepOnlyChangesOf(DiskUnit unit, const DiskPackFile& original) {
  const DiskPackFile* whole = createPack(unit);
  if (whole != nullptr && whole->geometry().sectorCount() == original.geometry().sectorCount()) {
    addChanges(nameOf(unit), PackChanges(original, *whole));
  }
  delete whole;
}

void MachineSnapshot::keepOnlyChangesOfTrident(int drive, const TridentPackFile& original) {
  const TridentPackFile* whole = createTridentPack(drive);
  if (whole != nullptr && whole->geometry().sectorCount() == original.geometry().sectorCount()) {
    addChanges(nameOfTrident(drive), PackChanges(original, *whole));
  }
  delete whole;
}

bool MachineSnapshot::hasChangesOf(DiskUnit unit) const {
  return _blocks.has(changesOf(nameOf(unit)));
}

bool MachineSnapshot::hasChangesOfTrident(int drive) const {
  return _blocks.has(changesOf(nameOfTrident(drive)));
}

PackChanges MachineSnapshot::changesOf(DiskUnit unit) const {
  return changesIn(nameOf(unit));
}

PackChanges MachineSnapshot::changesOfTrident(int drive) const {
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

bool MachineSnapshot::hasPack(DiskUnit unit) const {
  return _blocks.has(nameOf(unit));
}

bool MachineSnapshot::hasTridentPack(int drive) const {
  return _blocks.has(nameOfTrident(drive));
}

DiskPackFile* MachineSnapshot::createPack(DiskUnit unit) const {
  if (!hasPack(unit)) {
    return nullptr;
  }
  return new DiskPackFile(Inflater::inflated(_blocks.at(nameOf(unit))));
}

TridentPackFile* MachineSnapshot::createTridentPack(int drive) const {
  if (!hasTridentPack(drive)) {
    return nullptr;
  }
  const std::string name = nameOfTrident(drive);
  Inflater          image(_blocks.at(name));
  return new TridentPackFile(_hardware.tridentGeometry(drive), &image, name);
}

void MachineSnapshot::restoreScreen(FrameBuffer* screen) const {
  const CompressedSnapshot state(_blocks.at(STATE));
  SnapshotReader           reader(state.snapshot());
  reader.openSection(DISPLAY);
  reader.openSection(FRAME_BUFFER);
  screen->restoreFrom(&reader);
}

void MachineSnapshot::restore(InterimSession* session) const {
  const CompressedSnapshot state(_blocks.at(STATE));
  SnapshotReader           reader(state.snapshot());
  session->restoreFrom(&reader);
  putBackSheets(session);
}

std::string MachineSnapshot::nameOfSheet(int page) {
  return "printed sheet " + std::to_string(page + 1);
}

void MachineSnapshot::addSheets(const PrintTray& tray) {
  for (int page = 0; page < tray.pages(); page++) {
    _blocks.add(nameOfSheet(page), savedBy(tray.page(page)));
  }
}

void MachineSnapshot::putBackSheets(InterimSession* session) const {
  for (int page = 0; _blocks.has(nameOfSheet(page)); page++) {
    putBackSheet(_blocks.at(nameOfSheet(page)), session);
  }
}

void MachineSnapshot::putBackSheet(const std::vector<unsigned char>& compressed, InterimSession* session) {
  const CompressedSnapshot saved(compressed);
  SnapshotReader           reader(saved.snapshot());
  PrintedPage*             sheet = new PrintedPage();
  sheet->restoreFrom(&reader);
  session->putBackInPrintTray(*sheet);
  delete sheet;
}

std::vector<unsigned char> MachineSnapshot::bytes() const {
  return _blocks.bytes();
}
