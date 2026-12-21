#include "doctest.h"

#include "acceptance/PackFileWords.hpp"
#include "acceptance/TwoDiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"

#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const int            DIABLO_31_CYLINDERS = 203;
static const int            DRIVE_PAGES         = DIABLO_31_CYLINDERS * 24;
static const int            NEXT_RDA            = 0;
static const unsigned short DISK_BIT            = 2;

TEST_CASE("TwoDiskPack reads the cylinders after the first drive's from the second drive, as the Alto OS numbers the virtual disk addresses of a two-disk file system") {
  DiskPackFake first;
  DiskPackFake second;
  TwoDiskPack  pack(&first, &second);
  CHECK(pack.geometry().cylinders() == 2 * DIABLO_31_CYLINDERS);
  CHECK(pack.read(5, 1, 7, DiskRecord::DATA, 9) == first.read(5, 1, 7, DiskRecord::DATA, 9));
  CHECK(pack.read(DIABLO_31_CYLINDERS + 5, 1, 7, DiskRecord::DATA, 9) == second.read(5, 1, 7, DiskRecord::DATA, 9));
}

TEST_CASE("TwoDiskPack gives a label's real disk address with the disk bit as the same page's address past the first drive's cylinders, so a file's pages link across the two drives (Alto OS disk address: sector, cylinder, head, disk, restore)") {
  DiskPackFake first;
  DiskPackFake second;
  TwoDiskPack  pack(&first, &second);
  second.write(4, 0, 2, DiskRecord::LABEL, NEXT_RDA, (unsigned short) (AltoPackBuilder::rdaOf(101) | DISK_BIT));
  first.write(4, 0, 2, DiskRecord::LABEL, NEXT_RDA, AltoPackBuilder::rdaOf(101));
  CHECK(pack.read(DIABLO_31_CYLINDERS + 4, 0, 2, DiskRecord::LABEL, NEXT_RDA) == AltoPackBuilder::rdaOf(DRIVE_PAGES + 101));
  CHECK(pack.read(4, 0, 2, DiskRecord::LABEL, NEXT_RDA) == AltoPackBuilder::rdaOf(101));
}

TEST_CASE("PackFileWords reads through TwoDiskPack a file SysDir on the first drive names on the second drive") {
  const unsigned short word = 0123456;
  DiskPackFake         first;
  DiskPackFake         second;
  AltoPackBuilder      firstBuilder(first);
  AltoPackBuilder      secondBuilder(second);
  firstBuilder.writeSysDir(2, {DRIVE_PAGES + 100});
  secondBuilder.chainPages({100, 101}, 2);
  secondBuilder.writeLeader(100, "align.press", 0, 0);
  secondBuilder.writeData(101, 0, word);
  second.write(4, 0, 4, DiskRecord::LABEL, NEXT_RDA, (unsigned short) (AltoPackBuilder::rdaOf(101) | DISK_BIT));
  TwoDiskPack pack(&first, &second);
  CHECK(PackFileWords::of(pack, "align.press") == std::vector<unsigned short>({word}));
}

TEST_SUITE_END();
