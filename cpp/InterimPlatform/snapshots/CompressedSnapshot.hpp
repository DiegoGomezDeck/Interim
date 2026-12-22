#ifndef CompressedSnapshot_hpp
#define CompressedSnapshot_hpp

#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <memory>
#include <vector>


class CompressedSnapshot {
private:
  static const int BYTE_BITS = 8;

  static std::vector<unsigned char> bytesOf(const Snapshot& snapshot);

public:
  template <class Originator>
  static std::vector<unsigned char> savedBy(const Originator& originator) {
    const std::unique_ptr<Snapshot> snapshot = std::make_unique<Snapshot>();
    SnapshotWriter                  writer(snapshot.get());
    originator.saveTo(&writer);
    return bytesOf(*snapshot);
  }

  static std::unique_ptr<Snapshot> snapshotIn(const std::vector<unsigned char>& compressed);

};


#endif
