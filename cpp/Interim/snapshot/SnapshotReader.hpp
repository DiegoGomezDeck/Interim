#ifndef SnapshotReader_hpp
#define SnapshotReader_hpp

#include "snapshot/Snapshot.hpp"


class SnapshotReader {
private:
  const Snapshot* const _snapshot;
  int                   _next;

public:
  explicit SnapshotReader(const Snapshot* snapshot);

  bool isAtEnd() const;

  unsigned short readWord();

};


#endif
