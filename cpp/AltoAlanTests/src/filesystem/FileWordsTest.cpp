#include "doctest.h"

#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/DiskAddress.hpp"
#include "filesystem/FileWords.hpp"

#include <vector>


static const int PAGE_WORDS = 256;
static const int LEADER_VDA = 100;

static std::vector<unsigned short> wordsOf(FileWords words) {
  std::vector<unsigned short> read;
  while (words.hasNext()) {
    read.push_back(words.next());
  }
  return read;
}

TEST_CASE("FileWords reads the data words of a file page after page, as many in each page as its label's byte count holds") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.chainPages({LEADER_VDA, 101, 205}, 4);
  builder.writeData(LEADER_VDA, 0, 0x1111);
  builder.writeData(101, 0, 0x0101);
  builder.writeData(101, PAGE_WORDS - 1, 0x01FF);
  builder.writeData(205, 0, 0xCD00);
  builder.writeData(205, 1, 0xCD01);
  const std::vector<unsigned short> words = wordsOf(FileWords(&pack, DiskAddress::fromVDA(LEADER_VDA)));
  REQUIRE(words.size()        == PAGE_WORDS + 2);
  CHECK(words[0]              == 0x0101);
  CHECK(words[PAGE_WORDS - 1] == 0x01FF);
  CHECK(words[PAGE_WORDS]     == 0xCD00);
  CHECK(words[PAGE_WORDS + 1] == 0xCD01);
}

TEST_CASE("FileWords reads the word that holds the last byte of a page with an odd byte count, and skips empty pages") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.chainPages({LEADER_VDA, 101, 102}, 3);
  builder.writeByteCount(101, 0);
  CHECK(wordsOf(FileWords(&pack, DiskAddress::fromVDA(LEADER_VDA))).size() == 2);
}

TEST_CASE("FileWords has no word for a file with only its leader page") {
  DiskPackFake    pack;
  AltoPackBuilder builder(pack);
  builder.chainPages({LEADER_VDA}, 0);
  CHECK(wordsOf(FileWords(&pack, DiskAddress::fromVDA(LEADER_VDA))).empty());
}
