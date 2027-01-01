#include "RunPacks.hpp"

#include "trident/TridentController.hpp"


RunPacks::RunPacks(const std::vector<std::string>& tridents) :
  _pack0(nullptr),
  _pack1(nullptr),
  _tridentPacks(tridents)
{
}

RunPacks::RunPacks(const Run& run, const std::string& restricted) :
  RunPacks(run.tridentsIn(restricted))
{
  if (run.hasDrive0()) {
    _pack0 = new DiskPackFile(run.drive0In(restricted));
  }
  if (run.hasDrive1()) {
    _pack1 = new DiskPackFile(run.drive1In(restricted));
  }
}

RunPacks::RunPacks(const MachineSnapshot& snapshot) :
  RunPacks(std::vector<std::string>())
{
  _pack0 = snapshot.createPack(DiskUnit::DP0);
  _pack1 = snapshot.createPack(DiskUnit::DP1);
  for (int drive = 0; drive < TridentController::DRIVES; drive++) {
    _tridentPacks.add(snapshot.createTridentPack(drive));
  }
}

RunPacks::~RunPacks() {
  delete _pack0;
  delete _pack1;
}

void RunPacks::loadInto(InterimSession* session) const {
  load(session, DiskUnit::DP0, _pack0);
  load(session, DiskUnit::DP1, _pack1);
  loadTridentPacksInto(session);
}

void RunPacks::change(DiskUnit unit, const std::string& path, InterimSession* session) {
  DiskPackFile* const       inserted = new DiskPackFile(path);
  const DiskPackFile* const removed  = pack(unit);
  load(session, unit, inserted);
  if (unit == DiskUnit::DP0) {
    _pack0 = inserted;
  } else {
    _pack1 = inserted;
  }
  delete removed;
}

const DiskPackFile* RunPacks::pack(DiskUnit unit) const {
  return unit == DiskUnit::DP0 ? _pack0 : _pack1;
}

const TridentPackFile* RunPacks::tridentPack(int drive) const {
  return _tridentPacks.pack(drive);
}

void RunPacks::load(InterimSession* session, DiskUnit unit, DiskPackFile* pack) {
  if (pack != NULL) {
    session->loadPack(unit, pack);
  }
}

void RunPacks::loadTridentPacksInto(InterimSession* session) const {
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != NULL) {
      session->loadTridentPack(drive, _tridentPacks.pack(drive));
    }
  }
}

void RunPacks::save(DiskUnit unit, const DiskPackFile* pack, MachineSnapshot* snapshot) {
  if (pack != NULL) {
    snapshot->addPack(unit, *pack);
  }
}

void RunPacks::saveIn(MachineSnapshot* snapshot) const {
  save(DiskUnit::DP0, _pack0, snapshot);
  save(DiskUnit::DP1, _pack1, snapshot);
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != NULL) {
      snapshot->addTridentPack(drive, *_tridentPacks.pack(drive));
    }
  }
}
