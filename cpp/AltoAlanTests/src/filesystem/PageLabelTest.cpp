#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/DiskAddress.hpp"
#include "filesystem/PageLabel.hpp"


static const int NEXT_RDA = 0;
static const int NBYTES   = 3;

TEST_CASE("PageLabel reads the label of a page as the Alto OS manual (Disks & Bfs) describes it: the next page's real disk address in word 0, the bytes of data in word 3") {
  DiskPackFake         pack;
  const DiskAddress    address(20, 1, 11);
  const unsigned short nextRDA = 0xB0A4;
  pack.write(20, 1, 11, DiskRecord::LABEL, NEXT_RDA, nextRDA);
  pack.write(20, 1, 11, DiskRecord::LABEL, NBYTES, 300);
  const PageLabel label(&pack, address);
  CHECK(label.nbytes()     == 300);
  CHECK_FALSE(label.isLast());
  CHECK(label.next().vda() == DiskAddress::fromRDA(nextRDA).vda());
}

TEST_CASE("PageLabel tells the last page of a file by its next link of 0") {
  DiskPackFake pack;
  pack.write(0, 0, 1, DiskRecord::LABEL, NEXT_RDA, 0);
  CHECK(PageLabel(&pack, DiskAddress(0, 0, 1)).isLast());
}
