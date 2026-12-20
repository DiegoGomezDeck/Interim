#include "SnapshotWriter.hpp"


SnapshotWriter::SnapshotWriter(Snapshot* snapshot) :
  _snapshot(snapshot)
{
}

void SnapshotWriter::writeWord(unsigned short word) {
  _snapshot->append(word);
}
