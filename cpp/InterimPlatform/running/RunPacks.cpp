#include "RunPacks.hpp"

#include "trident/TridentController.hpp"


RunPacks::RunPacks(const Run& run, const std::string& restricted) :
  _pack0(run.hasDrive0() ? new DiskPackFile(run.drive0In(restricted)) : NULL),
  _pack1(run.hasDrive1() ? new DiskPackFile(run.drive1In(restricted)) : NULL),
  _tridentPacks(run.tridentsIn(restricted))
{
}

RunPacks::RunPacks(const MachineSnapshot& snapshot) :
  _pack0(snapshot.pack(DiskUnit::DP0)),
  _pack1(snapshot.pack(DiskUnit::DP1)),
  _tridentPacks(tridentPacksIn(snapshot))
{
}

std::vector<std::unique_ptr<TridentPackFile>> RunPacks::tridentPacksIn(const MachineSnapshot& snapshot) {
  std::vector<std::unique_ptr<TridentPackFile>> packs;
  for (int drive = 0; drive < TridentController::DRIVES; drive++) {
    packs.push_back(snapshot.tridentPack(drive));
  }
  return packs;
}

void RunPacks::loadInto(InterimSession* session) const {
  load(session, DiskUnit::DP0, _pack0.get());
  load(session, DiskUnit::DP1, _pack1.get());
  loadTridentPacksInto(session);
}

const DiskPackFile* RunPacks::pack(DiskUnit unit) const {
  return unit == DiskUnit::DP0 ? _pack0.get() : _pack1.get();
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

void RunPacks::saveIn(MachineSnapshot* snapshot) const {
  for (const DiskUnit unit : { DiskUnit::DP0, DiskUnit::DP1 }) {
    if (pack(unit) != NULL) {
      snapshot->addPack(unit, *pack(unit));
    }
  }
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != NULL) {
      snapshot->addTridentPack(drive, *_tridentPacks.pack(drive));
    }
  }
}
