#include "doctest.h"

#include "snapshots/NamedBlocks.hpp"

#include <stdexcept>
#include <vector>


typedef std::vector<unsigned char> Bytes;

TEST_CASE("NamedBlocks are bytes that name each of their blocks: the length of the name in four bytes, high first, the name, the length of the block and the block, which every later version has to read") {
  NamedBlocks blocks;
  blocks.add("state", {7, 8});
  blocks.add("pack", {});
  CHECK(blocks.bytes() == Bytes({0, 0, 0, 4, 'p', 'a', 'c', 'k', 0, 0, 0, 0, 0, 0, 0, 5, 's', 't', 'a', 't', 'e', 0, 0, 0, 2, 7, 8}));
}

TEST_CASE("NamedBlocks are found by their names in the bytes, and a name that is not there is refused") {
  NamedBlocks written;
  written.add("state", {7, 8});
  written.add("long", Bytes(70000, 3));
  const NamedBlocks blocks(written.bytes());
  CHECK(blocks.at("state") == Bytes({7, 8}));
  CHECK(blocks.at("long") == Bytes(70000, 3));
  CHECK_FALSE(blocks.has("pack"));
  CHECK_THROWS_WITH_AS(blocks.at("pack"), "the snapshot has no pack", std::runtime_error);
}

TEST_CASE("NamedBlocks refuse bytes that end inside a length, a name or a block") {
  NamedBlocks written;
  written.add("state", {7, 8});
  const Bytes whole = written.bytes();
  for (long length = 1; length < (long) whole.size(); length++) {
    CHECK_THROWS_WITH_AS(NamedBlocks(Bytes(whole.begin(), whole.begin() + length)), "the snapshot is cut short", std::runtime_error);
  }
}
