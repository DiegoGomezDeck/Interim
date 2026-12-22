#include "SnapshotStep.hpp"


SnapshotStep::SnapshotStep(const std::string& path) :
  _path(path)
{
}

long long SnapshotStep::cycles() const {
  return 0;
}

void SnapshotStep::performOn(OperatedRoom* room) const {
  room->saveSnapshot(_path);
}
