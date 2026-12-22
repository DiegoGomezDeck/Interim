#ifndef SnapshotCopy_hpp
#define SnapshotCopy_hpp

#include "doctest.h"

#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <memory>


class SnapshotCopy {
public:
  template <class Originator>
  static void restore(const Originator& from, Originator* to) {
    const std::unique_ptr<Snapshot> snapshot(new Snapshot());
    SnapshotWriter                  writer(snapshot.get());
    from.saveTo(&writer);
    SnapshotReader reader(snapshot.get());
    to->restoreFrom(&reader);
  }

  template <class Originator>
  static void copy(const Originator& from, Originator* to) {
    restore(from, to);
    REQUIRE(savesTheSame(from, *to));
  }

  template <class Originator>
  static bool savesTheSame(const Originator& first, const Originator& second) {
    const std::unique_ptr<Snapshot> firstSnapshot(new Snapshot());
    const std::unique_ptr<Snapshot> secondSnapshot(new Snapshot());
    SnapshotWriter                  firstWriter(firstSnapshot.get());
    SnapshotWriter                  secondWriter(secondSnapshot.get());
    first.saveTo(&firstWriter);
    second.saveTo(&secondWriter);
    if (firstSnapshot->size() != secondSnapshot->size()) {
      return false;
    }
    for (int index = 0; index < firstSnapshot->size(); index++) {
      if (firstSnapshot->word(index) != secondSnapshot->word(index)) {
        return false;
      }
    }
    return true;
  }

};


#endif
