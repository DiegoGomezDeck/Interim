#include "MachineHardware.hpp"

#include "HostAddress.hpp"
#include "SharedConversions.hpp"
#include "session/RunAssembly.hpp"
#include "session/TridentPackGeometry.hpp"


static const std::string NONE      = "";
static const std::string DIABLO_31 = "Diablo 31";
static const std::string DIABLO_44 = "Diablo 44";
static const std::string T80       = "T-80";
static const std::string T300      = "T-300";
static const std::string DSK44     = ".dsk44";
static const std::string DIABLO    = "drive ";
static const std::string TRIDENT   = "Trident drive ";

MachineHardware::MachineHardware(const Run& run) :
  _systemName(run.systemName()),
  _controlRAM(run.controlRAM()),
  _hostAddress(run.hostAddress()),
  _boards(RunAssembly::boardsOf(run)),
  _diabloPacks({ diabloPackOf(run.drive0()), diabloPackOf(run.drive1()) }),
  _tridentPacks()
{
  for (size_t drive = 0; drive < SharedConversions::toIndex(TRIDENT_DRIVES); drive++) {
    _tridentPacks.push_back(drive < run.tridents().size() ? tridentPackOf(run.tridents()[drive]) : NONE);
  }
}

MachineHardware::MachineHardware(SnapshotReader* reader) :
  _systemName(reader->readText("system", NONE)),
  _controlRAM(reader->readText("control RAM", NONE)),
  _hostAddress(reader->readInt("host address", 0)),
  _boards(reader->readBool("Trident board", false), reader->readBool("Dover", false)),
  _diabloPacks(),
  _tridentPacks()
{
  for (int drive = 0; drive < DIABLO_DRIVES; drive++) {
    _diabloPacks.push_back(reader->readText(DIABLO + std::to_string(drive), NONE));
  }
  for (int drive = 0; drive < TRIDENT_DRIVES; drive++) {
    _tridentPacks.push_back(reader->readText(TRIDENT + std::to_string(drive), NONE));
  }
}

void MachineHardware::saveTo(SnapshotWriter* writer) const {
  writer->writeText("system", _systemName);
  writer->writeText("control RAM", _controlRAM);
  writer->writeInt("host address", _hostAddress);
  writer->writeBool("Trident board", _boards.hasTrident());
  writer->writeBool("Dover", _boards.hasOrbit());
  for (int drive = 0; drive < DIABLO_DRIVES; drive++) {
    writer->writeText(DIABLO + std::to_string(drive), _diabloPacks[SharedConversions::toIndex(drive)]);
  }
  for (int drive = 0; drive < TRIDENT_DRIVES; drive++) {
    writer->writeText(TRIDENT + std::to_string(drive), _tridentPacks[SharedConversions::toIndex(drive)]);
  }
}

std::string MachineHardware::diabloPackOf(const std::string& image) {
  if (image.empty()) {
    return NONE;
  }
  const bool isDiablo44 = image.size() > DSK44.size() && image.compare(image.size() - DSK44.size(), DSK44.size(), DSK44) == 0;
  return isDiablo44 ? DIABLO_44 : DIABLO_31;
}

std::string MachineHardware::tridentPackOf(const std::string& source) {
  if (source.empty()) {
    return NONE;
  }
  return TridentPackGeometry::of(source).heads() == PackGeometry::T80.heads() ? T80 : T300;
}

const std::string& MachineHardware::systemName() const {
  return _systemName;
}

std::string MachineHardware::hostAddress() const {
  return HostAddress::textOf(_hostAddress);
}

const PackGeometry& MachineHardware::tridentGeometry(int drive) const {
  return _tridentPacks.at(SharedConversions::toIndex(drive)) == T80 ? PackGeometry::T80 : PackGeometry::T300;
}

std::string MachineHardware::differenceFrom(const MachineHardware& room) const {
  const std::vector<std::string> own    = features();
  const std::vector<std::string> others = room.features();
  for (size_t feature = 0; feature < own.size(); feature++) {
    if (own[feature] != others[feature]) {
      return own[feature] + ", and the room's " + others[feature];
    }
  }
  return "";
}

std::vector<std::string> MachineHardware::features() const {
  std::vector<std::string> features = {
    "is an " + _systemName,
    "has " + _controlRAM + " of control RAM",
    "has host address " + hostAddress(),
    _boards.hasTrident() ? "has a Trident board" : "has no Trident board",
    _boards.hasOrbit() ? "has a Dover printer" : "has no Dover printer"
  };
  for (int drive = 0; drive < DIABLO_DRIVES; drive++) {
    features.push_back(packIn(DIABLO + std::to_string(drive), _diabloPacks[SharedConversions::toIndex(drive)]));
  }
  for (int drive = 0; drive < TRIDENT_DRIVES; drive++) {
    features.push_back(packIn(TRIDENT + std::to_string(drive), _tridentPacks[SharedConversions::toIndex(drive)]));
  }
  return features;
}

std::string MachineHardware::packIn(const std::string& drive, const std::string& pack) {
  return "has " + (pack.empty() ? "no" : "a " + pack) + " pack in " + drive;
}
