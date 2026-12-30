#include "StartFromSnapshot.hpp"

#include "SharedConversions.hpp"


StartFromSnapshot::StartFromSnapshot(const RoomSnapshot& snapshot) :
  _snapshot(snapshot)
{
}

RunSession StartFromSnapshot::sessionOf(const Room& room, int machine, const PROMImages* proms, InterimSessionHost* host) const {
  return RunSession(room.machine(machine).run(), proms, _snapshot.machinesFor(room).at(SharedConversions::toIndex(machine)), host);
}

bool StartFromSnapshot::isFromScratch() const {
  return false;
}
