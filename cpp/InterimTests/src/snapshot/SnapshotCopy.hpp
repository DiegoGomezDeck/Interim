#ifndef SnapshotCopy_hpp
#define SnapshotCopy_hpp

#include "doctest.h"

#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotEntries.hpp"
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
    const SnapshotEntries firstEntries  = SnapshotEntries::savedBy(first);
    const SnapshotEntries secondEntries = SnapshotEntries::savedBy(second);
    const bool            same          = firstEntries == secondEntries;
    if (!same) {
      MESSAGE("they save another " << firstEntries.firstDifferenceFrom(secondEntries));
    }
    return same;
  }

};


#endif
