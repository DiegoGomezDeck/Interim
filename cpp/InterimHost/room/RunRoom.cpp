#include "RunRoom.hpp"

#include "RoomJSON.hpp"


Room RunRoom::of(const RunFolder* folder, const Run& run) {
  return Room(run).withSnapshots(RoomJSON::read(run.file(), folder->text(run.file())).snapshots());
}
