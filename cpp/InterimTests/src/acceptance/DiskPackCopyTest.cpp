#include "doctest.h"

#include "acceptance/DiskPackCopy.hpp"
#include "disk/DiabloDrive.hpp"
#include "disk/DiskAddress.hpp"
#include "disk/DiskRecord.hpp"
#include "fakes/DiskPackFake.hpp"


TEST_SUITE_BEGIN("acceptance");

TEST_CASE("DiskPackCopy writes every word of the header, label and data records of each sector of a pack onto another") {
  const int          cylinders   = 2;
  const int          recordWords = DiabloDrive::wordsOf(DiskRecord::HEADER) + DiabloDrive::wordsOf(DiskRecord::LABEL) + DiabloDrive::wordsOf(DiskRecord::DATA);
  DiskPackFake       pack(cylinders);
  DiskPackFake       copy(cylinders);
  pack.write(1, 1, 11, DiskRecord::HEADER, 1, 0123456);
  pack.write(1, 0, 5, DiskRecord::LABEL, 7, 0054321);
  pack.write(0, 1, 3, DiskRecord::DATA, 255, 0177001);
  DiskPackCopy::copy(pack, &copy);
  CHECK(copy.writes() == cylinders * DiskAddress::HEADS * DiskAddress::TRACK_SECTORS * recordWords);
  CHECK(copy.read(1, 1, 11, DiskRecord::HEADER, 1) == 0123456);
  CHECK(copy.read(1, 0, 5, DiskRecord::LABEL, 7)   == 0054321);
  CHECK(copy.read(0, 1, 3, DiskRecord::DATA, 255)  == 0177001);
}

TEST_SUITE_END();
