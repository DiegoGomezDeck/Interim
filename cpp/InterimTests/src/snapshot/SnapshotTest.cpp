#include "doctest.h"

#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <memory>
#include <stdexcept>


TEST_CASE("Snapshot starts with no word") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  CHECK(snapshot->size() == 0);
}

TEST_CASE("SnapshotWriter appends each word it writes to its Snapshot, in order") {
  const unsigned short            first  = 0123456;
  const unsigned short            second = 0177777;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeWord(first);
  writer.writeWord(second);
  CHECK(snapshot->size() == 2);
  CHECK(snapshot->word(0) == first);
  CHECK(snapshot->word(1) == second);
}

TEST_CASE("SnapshotReader reads the words of its Snapshot from the first, in the order they were written") {
  const unsigned short            first  = 0123456;
  const unsigned short            second = 0177777;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeWord(first);
  writer.writeWord(second);
  SnapshotReader reader(snapshot.get());
  CHECK(!reader.isAtEnd());
  CHECK(reader.readWord() == first);
  CHECK(reader.readWord() == second);
  CHECK(reader.isAtEnd());
}

TEST_CASE("SnapshotReader refuses to read past the last word of its Snapshot") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotReader                  reader(snapshot.get());
  CHECK_THROWS_AS(reader.readWord(), std::logic_error);
}

TEST_CASE("Snapshot holds 512K words, more than an Alto II XM with 3K of control RAM and two drives needs, and refuses one more") {
  const int                       capacity = 02000000;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  for (int i = 0; i < capacity; i++) {
    writer.writeWord(0);
  }
  CHECK(snapshot->size() == capacity);
  CHECK_THROWS_AS(writer.writeWord(0), std::logic_error);
}
