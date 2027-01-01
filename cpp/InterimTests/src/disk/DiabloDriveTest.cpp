#include "doctest.h"

#include "disk/DiabloDrive.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/DiskPackFake.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int WORD_TIMES = 347;

class MeasuredPackSpy : public DiskPackFake {
public:
  mutable int measures;

  MeasuredPackSpy() :
    measures(0)
  {
  }

  PackGeometry geometry() const override {
    measures++;
    return DiskPackFake::geometry();
  }

};

TEST_CASE("DiabloDrive without a pack is not loaded and reads 0 in every word time of a sector (ContrAlto's 347 word times)") {
  const unsigned short zero = 0;
  const DiabloDrive    drive;
  CHECK_FALSE(drive.isLoaded());
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    CHECK(drive.read(wordTime) == zero);
  }
}

TEST_CASE("DiabloDrive with a pack presents the header of cylinder 0, head 0, sector 0 after its gap: the sync word 1, the 2 words last first, and their checksum, 521B XOR the words (ContrAlto's sector layout)") {
  const int            sync     = 44;
  const unsigned short syncWord = 1;
  const unsigned short zero     = 0;
  const unsigned short word0    = DiskPackFake::word(0, 0, 0, DiskRecord::HEADER, 0);
  const unsigned short word1    = DiskPackFake::word(0, 0, 0, DiskRecord::HEADER, 1);
  const unsigned short checksum = (unsigned short) (0521 ^ word0 ^ word1);
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  CHECK(drive.isLoaded());
  for (int wordTime = 0; wordTime < sync; wordTime++) {
    CHECK(drive.read(wordTime) == zero);
  }
  CHECK(drive.read(sync)     == syncWord);
  CHECK(drive.read(sync + 1) == word1);
  CHECK(drive.read(sync + 2) == word0);
  CHECK(drive.read(sync + 3) == checksum);
}

static void checkRecord(const DiabloDrive& drive, DiskRecord record, int sync, int words) {
  const unsigned short syncWord = 1;
  int                  checksum = 0521;
  CHECK(drive.read(sync) == syncWord);
  for (int index = 0; index < words; index++) {
    const unsigned short word = DiskPackFake::word(0, 0, 0, record, words - 1 - index);
    CHECK(drive.read(sync + 1 + index) == word);
    checksum ^= word;
  }
  CHECK(drive.read(sync + 1 + words) == checksum);
}

TEST_CASE("DiabloDrive presents the label (8 words) and the data (256 words) as the header, each after its gap and sync word, last word first, with its checksum, and a gap to the end of the sector") {
  const int            labelSync  = 58;
  const int            labelWords = 8;
  const int            dataSync   = 78;
  const int            dataWords  = 256;
  const int            lastGap    = dataSync + dataWords + 2;
  const unsigned short zero       = 0;
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  checkRecord(drive, DiskRecord::LABEL, labelSync, labelWords);
  checkRecord(drive, DiskRecord::DATA, dataSync, dataWords);
  for (int wordTime = lastGap; wordTime < WORD_TIMES; wordTime++) {
    CHECK(drive.read(wordTime) == zero);
  }
  CHECK(drive.read(labelSync - 1) == zero);
  CHECK(drive.read(dataSync - 1)  == zero);
}

TEST_CASE("DiabloDrive presents the sector under the selected head") {
  const int          headerSync = 44;
  const int          head       = 1;
  const int          sector     = 5;
  DiskPackFake       pack;
  DiabloDrive        drive;
  drive.loadPack(&pack);
  drive.selectHead(head);
  drive.selectSector(sector);
  CHECK(drive.read(headerSync + 2) == DiskPackFake::word(0, head, sector, DiskRecord::HEADER, 0));
}

TEST_CASE("DiabloDrive without a pack keeps reading 0 after a sector is selected") {
  const int            sector = 5;
  const unsigned short zero   = 0;
  DiabloDrive          drive;
  drive.selectSector(sector);
  CHECK(drive.read(44) == zero);
}

TEST_CASE("DiabloDrive moves its arm to the destination cylinder, and presents the sector of the new cylinder") {
  const int          headerSync  = 44;
  const int          destination = 2;
  const int          home        = 0;
  DiskPackFake       pack;
  DiabloDrive        drive;
  drive.loadPack(&pack);
  drive.moveArmTo(destination);
  CHECK(drive.cylinder() == destination);
  CHECK(drive.read(headerSync + 2) == DiskPackFake::word(destination, 0, 0, DiskRecord::HEADER, 0));
  drive.moveArmTo(home);
  CHECK(drive.cylinder() == home);
}

TEST_CASE("DiabloDrive has as many cylinders as its pack: 203 for a Diablo 31 pack (manual figure 7)") {
  const int          diablo31Cylinders = 203;
  DiskPackFake       pack;
  DiabloDrive        drive;
  drive.loadPack(&pack);
  CHECK(drive.cylinders() == diablo31Cylinders);
}

TEST_CASE("DiabloDrive writes a word time of the record words and checksums of the sector under the head, which reads back at once; it ignores writes to the gaps and sync words (ContrAlto 2)") {
  const int            labelSync = 58;
  const int            dataSync  = 78;
  const unsigned short word      = 0123456;
  const unsigned short zero      = 0;
  const unsigned short syncWord  = 1;
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.write(labelSync + 1, word);
  drive.write(labelSync + 9, word);
  drive.write(dataSync - 1, word);
  drive.write(dataSync, word);
  CHECK(drive.read(labelSync + 1) == word);
  CHECK(drive.read(labelSync + 9) == word);
  CHECK(drive.read(dataSync - 1)  == zero);
  CHECK(drive.read(dataSync)      == syncWord);
}

TEST_CASE("DiabloDrive starts a record where the controller writes its sync word, as the controller writes the sync word and the record in the word times KDATA_ gives them and nothing moves them to a fixed place (216389H sheet 12; AltoIICode3.mu KWD): a header started at word time 46 reads its sync word there and takes the record words written at 47 and 48, while the label stays at 58") {
  const int            headerSync = 46;
  const int            labelSync  = 58;
  const unsigned short syncWord   = 1;
  const unsigned short lastWord   = 0123456;
  const unsigned short firstWord  = 0154321;
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.startRecord(DiskRecord::HEADER, headerSync);
  drive.write(headerSync + 1, lastWord);
  drive.write(headerSync + 2, firstWord);
  CHECK(drive.read(headerSync)     == syncWord);
  CHECK(drive.read(headerSync + 1) == lastWord);
  CHECK(drive.read(headerSync + 2) == firstWord);
  CHECK(drive.read(labelSync)      == syncWord);
}

TEST_CASE("DiabloDrive commits a record from where the controller wrote its sync word: a header started at word time 9 reaches the pack with the words written at 10 and 11") {
  const int            headerSync = 9;
  const unsigned short lastWord   = 0123456;
  const unsigned short firstWord  = 0154321;
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.startRecord(DiskRecord::HEADER, headerSync);
  drive.write(headerSync + 1, lastWord);
  drive.write(headerSync + 2, firstWord);
  drive.selectSector(1);
  CHECK(pack.read(0, 0, 0, DiskRecord::HEADER, 1) == lastWord);
  CHECK(pack.read(0, 0, 0, DiskRecord::HEADER, 0) == firstWord);
}

TEST_CASE("DiabloDrive presents the gaps of each sector it loads as 0, whatever records the controller started in the sector before: a header started at word time 9 leaves no sync word at 9 in the next sector") {
  const int            headerSync = 9;
  const unsigned short zero       = 0;
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.startRecord(DiskRecord::HEADER, headerSync);
  drive.selectSector(1);
  CHECK(drive.read(headerSync) == zero);
}

TEST_CASE("DiabloDrive commits the written record words to the pack, last word first, when another sector comes under the head, and computes the checksum anew from them (ContrAlto 2)") {
  const int            labelSync = 58;
  const unsigned short word      = 0123456;
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.write(labelSync + 1, word);
  drive.write(labelSync + 9, 0);
  CHECK(pack.read(0, 0, 0, DiskRecord::LABEL, 7) == DiskPackFake::word(0, 0, 0, DiskRecord::LABEL, 7));
  drive.selectSector(1);
  CHECK(pack.read(0, 0, 0, DiskRecord::LABEL, 7) == word);
  drive.selectSector(0);
  CHECK(drive.read(labelSync + 1) == word);
  CHECK(drive.read(labelSync + 9) != 0);
}

TEST_CASE("DiabloDrive commits the written sector when the arm moves or another head is selected, and keeps it unread while the same head is selected again (ContrAlto 2)") {
  const int            headerSync = 44;
  const unsigned short word       = 0123456;
  DiskPackFake         pack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.write(headerSync + 3, word);
  drive.selectHead(0);
  CHECK(drive.read(headerSync + 3) == word);
  drive.write(headerSync + 1, word);
  drive.selectHead(1);
  CHECK(pack.read(0, 0, 0, DiskRecord::HEADER, 1) == word);
  drive.write(headerSync + 2, word);
  drive.moveArmTo(1);
  CHECK(pack.read(0, 1, 0, DiskRecord::HEADER, 0) == word);
}

TEST_CASE("DiabloDrive loading another pack brings the arm home: cylinder 0, head 0, sector 0 of the new pack under the heads (ContrAlto 2's LoadPack resets the drive)") {
  const int          headerSync = 44;
  const int          cylinder   = 2;
  const int          head       = 1;
  const int          sector     = 5;
  const int          home       = 0;
  DiskPackFake       pack;
  DiskPackFake       otherPack;
  DiabloDrive        drive;
  drive.loadPack(&pack);
  drive.moveArmTo(cylinder);
  drive.selectHead(head);
  drive.selectSector(sector);
  drive.loadPack(&otherPack);
  CHECK(drive.cylinder() == home);
  CHECK(drive.read(headerSync + 2) == DiskPackFake::word(0, 0, 0, DiskRecord::HEADER, 0));
}

TEST_CASE("DiabloDrive whose pack changes during a seek leaves its arm at cylinder 0 with the new pack, as the heads retract before the cartridge comes out (Diablo 81503-03, 2.3.2)") {
  const int    destination = 5;
  const int    home        = 0;
  DiskPackFake pack;
  DiskPackFake otherPack;
  DiabloDrive  drive;
  drive.loadPack(&pack);
  drive.startSeek(destination);
  drive.loadPack(&otherPack);
  drive.endSeek();
  CHECK(drive.cylinder() == home);
  CHECK_FALSE(drive.isSeeking());
}

TEST_CASE("DiabloDrive loading another pack commits the sector written on the pack it unloads, and never writes it on the new pack") {
  const int            labelSync = 58;
  const unsigned short word      = 0123456;
  const int            sector1   = 1;
  DiskPackFake         pack;
  DiskPackFake         otherPack;
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.write(labelSync + 1, word);
  drive.loadPack(&otherPack);
  CHECK(pack.read(0, 0, 0, DiskRecord::LABEL, 7) == word);
  drive.selectSector(sector1);
  CHECK(otherPack.read(0, 0, 0, DiskRecord::LABEL, 7) == DiskPackFake::word(0, 0, 0, DiskRecord::LABEL, 7));
}

TEST_CASE("DiabloDrive restored from a snapshot has its arm, head, sector and seek as saved, and the words of the sector under its head, written ones too, which it writes to its own pack when the sector passes") {
  const int            firstDataWord = 79;
  const unsigned short written       = 0123456;
  DiskPackFake         savedPack;
  DiskPackFake         restoredPack;
  DiabloDrive          saved;
  DiabloDrive          restored;
  saved.loadPack(&savedPack);
  restored.loadPack(&restoredPack);
  saved.moveArmTo(5);
  saved.selectHead(1);
  saved.selectSector(3);
  saved.write(firstDataWord, written);
  saved.startSeek(7);
  SnapshotCopy::copy(saved, &restored);
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    CHECK(restored.read(wordTime) == saved.read(wordTime));
  }
  CHECK(restored.cylinder() == 5);
  CHECK(restored.isSeeking());
  restored.endSeek();
  CHECK(restored.cylinder() == 7);
  CHECK(restoredPack.read(5, 1, 3, DiskRecord::DATA, 255) == written);
  CHECK(savedPack.read(5, 1, 3, DiskRecord::DATA, 255) != written);
}

TEST_CASE("DiabloDrive restored from a snapshot commits each record from where the controller wrote its sync word, as saved: a header started at word time 9 reaches its own pack with the words written at 10 and 11") {
  const int            headerSync = 9;
  const unsigned short lastWord   = 0123456;
  const unsigned short firstWord  = 0154321;
  DiskPackFake         savedPack;
  DiskPackFake         restoredPack;
  DiabloDrive          saved;
  DiabloDrive          restored;
  saved.loadPack(&savedPack);
  restored.loadPack(&restoredPack);
  saved.startRecord(DiskRecord::HEADER, headerSync);
  saved.write(headerSync + 1, lastWord);
  saved.write(headerSync + 2, firstWord);
  SnapshotCopy::copy(saved, &restored);
  restored.selectSector(1);
  CHECK(restoredPack.read(0, 0, 0, DiskRecord::HEADER, 1) == lastWord);
  CHECK(restoredPack.read(0, 0, 0, DiskRecord::HEADER, 0) == firstWord);
}

TEST_CASE("DiabloDrive with its arm on a cylinder past the end of a short pack image reads 0 in every word time and writes nothing to the image, as the image holds no such cylinder") {
  const int            shortImageCylinders = 100;
  const int            pastImage           = 150;
  const unsigned short zero                = 0;
  DiskPackFake         pack(shortImageCylinders);
  DiabloDrive          drive;
  drive.loadPack(&pack);
  drive.moveArmTo(pastImage);
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    CHECK(drive.read(wordTime) == zero);
  }
  drive.startRecord(DiskRecord::HEADER, DiabloDrive::syncWordTime(DiskRecord::HEADER));
  drive.write(DiabloDrive::syncWordTime(DiskRecord::HEADER) + 1, 0123456);
  drive.moveArmTo(0);
  CHECK(pack.writes() == 0);
}

TEST_CASE("DiabloDrive measures its pack when it is loaded and not again for each sector, so a port may measure it anew each time it is asked") {
  MeasuredPackSpy pack;
  DiabloDrive     drive;
  drive.loadPack(&pack);
  const int measuresToLoad = pack.measures;
  drive.selectSector(1);
  drive.selectHead(1);
  drive.moveArmTo(7);
  CHECK(pack.measures == measuresToLoad);
  CHECK(drive.cylinders() == pack.geometry().cylinders());
}
