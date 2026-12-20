#ifndef SnapshotWriter_hpp
#define SnapshotWriter_hpp

#include "snapshot/Snapshot.hpp"


class SnapshotWriter {
private:
  Snapshot* const _snapshot;

public:
  explicit SnapshotWriter(Snapshot* snapshot);

  void writeWord(unsigned short word);

};


#endif
