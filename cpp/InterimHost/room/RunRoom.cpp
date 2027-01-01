#include "RunRoom.hpp"

#include "RoomJSON.hpp"


Room RunRoom::of(const RunFolder* folder, const Run& run) {
  const Room written = RoomJSON::read(run.file(), folder->text(run.file()));
  return Room(run).withEntry(written.entry()).withSnapshots(written.snapshots()).withSetup(written.setup());
}
