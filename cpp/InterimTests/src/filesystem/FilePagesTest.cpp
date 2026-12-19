#include "doctest.h"

#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/DiskAddress.hpp"
#include "filesystem/FilePages.hpp"

#include <vector>


static const int LEADER_VDA = 100;

static std::vector<int> vdasOf(FilePages pages) {
  std::vector<int> vdas;
  while (pages.hasNext()) {
    vdas.push_back(pages.next().vda());
  }
  return vdas;
}

TEST_CASE("FilePages walks the data pages of a file, page 1 on, following the next links of their labels from the leader page") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.chainPages({LEADER_VDA, 101, 205, 3}, 10);
  CHECK(vdasOf(FilePages(&pack, DiskAddress::fromVDA(LEADER_VDA))) == std::vector<int>({101, 205, 3}));
}

TEST_CASE("FilePages has no page for a file with only its leader page") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.chainPages({LEADER_VDA}, 0);
  CHECK(vdasOf(FilePages(&pack, DiskAddress::fromVDA(LEADER_VDA))).empty());
}

TEST_CASE("FilePages stops after as many pages as the pack has when the labels of a damaged pack link the pages in a loop") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  const int       packPages = pack.cylinders() * 2 * 12;
  builder.chainPages({LEADER_VDA, 101, 102}, 0);
  builder.link(102, 101);
  CHECK(vdasOf(FilePages(&pack, DiskAddress::fromVDA(LEADER_VDA))).size() == (size_t) packPages);
}
