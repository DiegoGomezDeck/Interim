#include "OfferedSnapshots.hpp"

#include <exception>


OfferedSnapshots::OfferedSnapshots(const Room& room, const std::string& restricted, const OriginalPacks& packs, const InstalledPROMs& proms, const ResourceFiles* files) :
  _room(room),
  _restricted(restricted),
  _packs(packs),
  _proms(proms),
  _snapshots(room.snapshotsIn(restricted, files)),
  _refusals(_snapshots.size())
{
}

int OfferedSnapshots::size() const {
  return (int) _snapshots.size();
}

const NamedSnapshot& OfferedSnapshots::snapshot(int index) const {
  return _snapshots.at((size_t) index);
}

std::string OfferedSnapshots::file(int index) const {
  return snapshot(index).fileIn(_restricted);
}

bool OfferedSnapshots::isRefused(int index) const {
  return !refusal(index).empty();
}

const std::string& OfferedSnapshots::refusal(int index) const {
  return _refusals.at((size_t) index);
}

std::unique_ptr<RoomSnapshot> OfferedSnapshots::open(int index) {
  try {
    std::unique_ptr<RoomSnapshot> opened = std::make_unique<RoomSnapshot>(_packs.putBackIn(RoomSnapshot(file(index)), _room));
    opened->requirePROMs(_room, _proms);
    return opened;
  }
  catch (const std::exception& refused) {
    _refusals.at((size_t) index) = refused.what();
    return nullptr;
  }
}
