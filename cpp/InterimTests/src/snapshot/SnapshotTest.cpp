#include "doctest.h"

#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "words/Word16.hpp"
#include "words/WordFIFO.hpp"

#include <memory>
#include <stdexcept>
#include <string>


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

TEST_CASE("Snapshot holds 2M words, more than an Alto II XM with 3K of control RAM and two drives needs while its Dover prints a sheet, whose PrintedPage takes 3500 scan-lines of 256 words, and refuses one more") {
  const int                       capacity = 010000000;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  for (int i = 0; i < capacity; i++) {
    writer.writeWord(0);
  }
  CHECK(snapshot->size() == capacity);
  CHECK_THROWS_AS(writer.writeWord(0), std::logic_error);
}

TEST_CASE("SnapshotReader reads back the flags SnapshotWriter writes, one word each") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeBool(true);
  writer.writeBool(false);
  CHECK(snapshot->size() == 2);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readBool());
  CHECK(!reader.readBool());
}

TEST_CASE("SnapshotReader reads back the ints SnapshotWriter writes, two words each, the high one first") {
  const int                       positive = 0x12345678;
  const int                       negative = -2;
  const int                       lowest   = -2147483647 - 1;
  const int                       highest  = 2147483647;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeInt(positive);
  writer.writeInt(negative);
  writer.writeInt(lowest);
  writer.writeInt(highest);
  CHECK(snapshot->size() == 8);
  CHECK(snapshot->word(0) == 0x1234);
  CHECK(snapshot->word(1) == 0x5678);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readInt() == positive);
  CHECK(reader.readInt() == negative);
  CHECK(reader.readInt() == lowest);
  CHECK(reader.readInt() == highest);
}

TEST_CASE("SnapshotReader reads back the long longs SnapshotWriter writes, four words each, the highest one first") {
  const long long                 time     = 0x123456789ABCLL;
  const long long                 negative = -3;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeLong(time);
  writer.writeLong(negative);
  CHECK(snapshot->size() == 8);
  CHECK(snapshot->word(0) == 0);
  CHECK(snapshot->word(1) == 0x1234);
  CHECK(snapshot->word(3) == 0x9ABC);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readLong() == time);
  CHECK(reader.readLong() == negative);
}

TEST_CASE("SnapshotReader reads back the texts SnapshotWriter writes, as their length and a word for each character") {
  const std::string               reason = "task 0 (emulator) mpc 01234: ALUF 017 undefined";
  const std::string               empty  = "";
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeText(reason);
  writer.writeText(empty);
  CHECK(snapshot->size() == 2 + 47 + 2);
  CHECK(snapshot->word(2) == 't');
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readText() == reason);
  CHECK(reader.readText() == empty);
}

TEST_CASE("SnapshotReader reads back into a WordFIFO the words SnapshotWriter writes of one, in the order the FIFO hands them out, as its count and the words of its cells from its first") {
  const int                       capacity = 16;
  WordFIFO                        saved;
  WordFIFO                        restored;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  for (int word = 0; word < capacity + 3; word++) {
    saved.load(Word16::fromInt(0100 + word));
  }
  saved.take();
  restored.load(0);
  writer.writeFIFO(saved);
  CHECK(snapshot->size() == 2 + capacity);
  SnapshotReader reader(snapshot.get());
  reader.readFIFO(&restored);
  CHECK(restored.count() == capacity - 1);
  for (int word = 4; word < capacity + 3; word++) {
    CHECK(restored.take() == 0100 + word);
  }
  CHECK(restored.isEmpty());
}

TEST_CASE("SnapshotReader reads back into a WordFIFO the words its emptied cells keep, which it hands out round its ring when taken from while empty, as the Ethernet FIFO's read counter does (Ethernet schematic 216323E sheet 10)") {
  const int                       capacity = 16;
  const int                       kept     = 3;
  WordFIFO                        saved;
  WordFIFO                        restored;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  for (int word = 0; word < capacity; word++) {
    saved.load(Word16::fromInt(0200 + word));
  }
  for (int word = 0; word < capacity - kept; word++) {
    saved.take();
  }
  writer.writeFIFO(saved);
  SnapshotReader reader(snapshot.get());
  reader.readFIFO(&restored);
  CHECK(restored.count() == kept);
  for (int word = 0; word < 2 * capacity; word++) {
    CHECK(restored.take() == saved.take());
    CHECK(restored.count() == saved.count());
  }
}

TEST_CASE("Snapshot refuses the index of a word it does not hold") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  snapshot->append(1);
  CHECK_THROWS_WITH_AS(snapshot->word(1), "the snapshot has no word 1", std::logic_error);
  CHECK_THROWS_AS(snapshot->word(-1), std::logic_error);
}

TEST_CASE("SnapshotReader reads by its name each value SnapshotWriter wrote under one: words, flags, ints and long longs") {
  const unsigned short            kstat    = 0170001;
  const int                       lowest   = -2147483647 - 1;
  const long long                 time     = 0x123456789ABCLL;
  const long long                 negative = -3;
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeWord("KSTAT", kstat);
  writer.writeBool("SECLATE", true);
  writer.writeInt("sector", lowest);
  writer.writeLong("now", time);
  writer.writeLong("skew", negative);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readWord("KSTAT", 0) == kstat);
  CHECK(reader.readBool("SECLATE", false));
  CHECK(reader.readInt("sector", 0) == lowest);
  CHECK(reader.readLong("now", 0) == time);
  CHECK(reader.readLong("skew", 0) == negative);
}

TEST_CASE("SnapshotReader finds each value by its name in whatever order they are read") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeWord("T", 1);
  writer.writeWord("L", 2);
  writer.writeWord("M", 3);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readWord("M", 0) == 3);
  CHECK(reader.readWord("L", 0) == 2);
  CHECK(reader.readWord("T", 0) == 1);
}

TEST_CASE("SnapshotReader reads the current value of a name the snapshot lacks, and goes on to the names after it") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeWord("T", 1);
  writer.writeWord("M", 3);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readWord("T", 0) == 1);
  CHECK(reader.readWord("L", 0123456) == 0123456);
  CHECK(reader.readBool("SKIP", true));
  CHECK(reader.readInt("MPC", -1) == -1);
  CHECK(reader.readLong("now", -170) == -170);
  CHECK(reader.readWord("M", 0) == 3);
}

TEST_CASE("SnapshotReader passes over the names nobody asks for, and tells apart those that start alike") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeWord("KDATALoaded", 1);
  writer.writeWord("KDAT", 2);
  writer.writeWord("KDATA", 3);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readWord("KDATA", 0) == 3);
}

TEST_CASE("SnapshotReader reads as an int the word a snapshot of another build saved under the same name, as every number is saved alike") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeWord("IOCMD", 0177777);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readInt("IOCMD", 0) == 0177777);
}

TEST_CASE("SnapshotReader finds in each section the names SnapshotWriter wrote in it, the same ones in several, nested ones too, and in any order") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.openSection("disk");
  writer.writeInt("sector", 1);
  writer.openSection("drive 0");
  writer.writeInt("sector", 2);
  writer.closeSection();
  writer.openSection("drive 1");
  writer.writeInt("sector", 3);
  writer.closeSection();
  writer.writeWord("KSTAT", 4);
  writer.closeSection();
  writer.writeInt("sector", 5);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readInt("sector", 0) == 5);
  reader.openSection("disk");
  CHECK(reader.readWord("KSTAT", 0) == 4);
  reader.openSection("drive 1");
  CHECK(reader.readInt("sector", 0) == 3);
  reader.closeSection();
  reader.openSection("drive 0");
  CHECK(reader.readInt("sector", 0) == 2);
  reader.closeSection();
  CHECK(reader.readInt("sector", 0) == 1);
  reader.closeSection();
  CHECK(reader.readInt("sector", 0) == 5);
}

TEST_CASE("SnapshotReader reads the current values of a section the snapshot lacks, the ones of the sections in it too, and goes on after it") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeInt("sector", 1);
  writer.writeWord("KSTAT", 2);
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readInt("sector", 0) == 1);
  reader.openSection("Trident");
  CHECK(reader.readInt("sector", 7) == 7);
  reader.openSection("drive 0");
  CHECK(reader.readInt("sector", 8) == 8);
  reader.closeSection();
  reader.closeSection();
  CHECK(reader.readWord("KSTAT", 0) == 2);
}

TEST_CASE("SnapshotReader passes over a section nobody asks for, with the names in it") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.openSection("Trident");
  writer.writeWord("KSTAT", 1);
  writer.closeSection();
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readWord("KSTAT", 0123) == 0123);
}

TEST_CASE("SnapshotReader tells whether the section it reads has a name") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.openSection("disk");
  writer.writeWord("KSTAT", 1);
  writer.closeSection();
  SnapshotReader reader(snapshot.get());
  CHECK(reader.has("disk"));
  CHECK_FALSE(reader.has("KSTAT"));
  reader.openSection("disk");
  CHECK(reader.has("KSTAT"));
  CHECK_FALSE(reader.has("disk"));
}

TEST_CASE("SnapshotReader refuses a name whose content goes past the end of its section, as the snapshot is damaged") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.openSection("disk");
  writer.writeWord("T", 1);
  writer.closeSection();
  writer.writeWord("L", 2);
  const int lengthLow = 1 + 4 + 2 + 1 + 1 + 1;
  REQUIRE(snapshot->word(lengthLow) == 4);
  snapshot->replace(lengthLow, 5);
  SnapshotReader reader(snapshot.get());
  reader.openSection("disk");
  CHECK_THROWS_WITH_AS(reader.readWord("T", 0), "the snapshot is damaged at word 7", std::logic_error);
  snapshot->replace(lengthLow - 1, 0177777);
  CHECK_THROWS_AS(reader.readWord("T", 0), std::logic_error);
}

TEST_CASE("SnapshotReader refuses a number saved with another count of words, and says where it is") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.openSection("disk");
  writer.openSection("KSTAT");
  writer.closeSection();
  writer.closeSection();
  SnapshotReader reader(snapshot.get());
  reader.openSection("disk");
  CHECK_THROWS_WITH_AS(reader.readWord("KSTAT", 0), "the snapshot has 0 words of disk/KSTAT, not 4", std::logic_error);
}

TEST_CASE("SnapshotReader reads back a block of words and flags SnapshotWriter appended under one name, in order") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.openBlock("R");
  writer.appendWord(0123456);
  writer.appendWord(0177777);
  writer.appendBool(true);
  writer.closeBlock();
  writer.writeWord("T", 1);
  SnapshotReader reader(snapshot.get());
  reader.openBlock("R", 3);
  CHECK(reader.nextWord(0) == 0123456);
  CHECK(reader.nextWord(0) == 0177777);
  CHECK(reader.nextBool(false));
  reader.closeBlock();
  CHECK(reader.readWord("T", 0) == 1);
}

TEST_CASE("SnapshotReader reads the current words and flags of a block the snapshot lacks") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotReader                  reader(snapshot.get());
  reader.openBlock("R", 3);
  CHECK(reader.nextWord(1) == 1);
  CHECK(reader.nextWord(2) == 2);
  CHECK(reader.nextBool(true));
  reader.closeBlock();
}

TEST_CASE("SnapshotReader refuses a block of another count of words, as it is of other hardware, and says where it is") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.openSection("processor");
  writer.openBlock("S");
  writer.appendWord(1);
  writer.appendWord(2);
  writer.closeBlock();
  writer.closeSection();
  SnapshotReader reader(snapshot.get());
  reader.openSection("processor");
  CHECK_THROWS_WITH_AS(reader.openBlock("S", 3), "the snapshot has 2 words of processor/S, not 3", std::logic_error);
}

TEST_CASE("SnapshotReader reads by its name the text SnapshotWriter wrote, an empty one too, and the current text of a name the snapshot lacks") {
  const std::string               reason = "task 0 (emulator) mpc 01234: ALUF 017 undefined";
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  writer.writeText("haltReason", reason);
  writer.writeText("empty", "");
  SnapshotReader reader(snapshot.get());
  CHECK(reader.readText("haltReason", "") == reason);
  CHECK(reader.readText("empty", "current") == "");
  CHECK(reader.readText("other", "current") == "current");
}

TEST_CASE("SnapshotReader leaves as it is a WordFIFO whose name the snapshot lacks") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  WordFIFO                        fifo;
  SnapshotReader                  reader(snapshot.get());
  fifo.load(1);
  fifo.load(2);
  fifo.load(3);
  fifo.take();
  reader.readFIFO("FIFO", &fifo);
  CHECK(fifo.count() == 2);
  CHECK(fifo.take() == 2);
  CHECK(fifo.take() == 3);
}
