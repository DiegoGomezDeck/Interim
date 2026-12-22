#include "doctest.h"

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "snapshots/CompressedSnapshot.hpp"

#include <memory>
#include <vector>


class NumbersFake {
public:
  void saveTo(SnapshotWriter* writer) const {
    writer->writeInt("first", -2);
    writer->writeText("second", "101");
    writer->openBlock("memory");
    for (int word = 0; word < 1000; word++) {
      writer->appendWord(0170017);
    }
    writer->closeBlock();
  }

};

TEST_CASE("CompressedSnapshot keeps a snapshot as compressed bytes and gives it back word for word") {
  const std::vector<unsigned char> compressed = CompressedSnapshot::savedBy(NumbersFake());
  const std::unique_ptr<Snapshot>  snapshot   = CompressedSnapshot::snapshotIn(compressed);
  SnapshotReader                   reader(snapshot.get());
  CHECK(reader.readInt("first", 0) == -2);
  CHECK(reader.readText("second", "") == "101");
  reader.openBlock("memory", 1000);
  for (int word = 0; word < 1000; word++) {
    REQUIRE(reader.nextWord(0) == 0170017);
  }
  CHECK(compressed.size() < 2 * (size_t) snapshot->size());
}
