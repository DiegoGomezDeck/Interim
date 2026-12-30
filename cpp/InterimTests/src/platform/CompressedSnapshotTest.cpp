#include "doctest.h"

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "snapshots/CompressedSnapshot.hpp"

#include <stdexcept>
#include <vector>


TEST_CASE("CompressedSnapshot keeps a snapshot as compressed bytes and gives it back word for word") {
  const CompressedSnapshot saved;
  SnapshotWriter           writer(saved.snapshot());
  writer.writeInt("first", -2);
  writer.writeText("second", "101");
  writer.openBlock("memory");
  for (int word = 0; word < 1000; word++) {
    writer.appendWord(0170017);
  }
  writer.closeBlock();
  const std::vector<unsigned char> compressed = saved.bytes();
  const CompressedSnapshot         opened(compressed);
  SnapshotReader                   reader(opened.snapshot());
  CHECK(reader.readInt("first", 0) == -2);
  CHECK(reader.readText("second", "") == "101");
  reader.openBlock("memory", 1000);
  for (int word = 0; word < 1000; word++) {
    REQUIRE(reader.nextWord(0) == 0170017);
  }
  CHECK(compressed.size() < 2 * (size_t) saved.snapshot()->size());
}

TEST_CASE("CompressedSnapshot refuses damaged bytes") {
  CHECK_THROWS_AS(CompressedSnapshot(std::vector<unsigned char>{1, 2, 3}), std::runtime_error);
}
