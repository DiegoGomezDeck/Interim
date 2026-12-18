#include "doctest.h"

#include "fakes/AltoPackBuilder.hpp"
#include "fakes/DiskPackFake.hpp"
#include "filesystem/AltoFile.hpp"
#include "filesystem/SysDir.hpp"

#include <vector>


static const int            SYSDIR_LEADER_VDA = 1;
static const int            PAGE_WORDS        = 256;
static const unsigned short FILE_TYPE         = 1 << 10;
static const unsigned short FREE_TYPE         = 0 << 10;

static void writeSysDir(DiskPackFake& pack, const std::vector<int>& dataVDAs, const std::vector<unsigned short>& words) {
  AltoPackBuilder  builder(pack);
  std::vector<int> pages = {SYSDIR_LEADER_VDA};
  pages.insert(pages.end(), dataVDAs.begin(), dataVDAs.end());
  builder.chainPages(pages, (int) (words.size() - (dataVDAs.size() - 1) * PAGE_WORDS) * 2);
  for (size_t index = 0; index < words.size(); index++) {
    builder.writeData(dataVDAs[index / PAGE_WORDS], (int) (index % PAGE_WORDS), words[index]);
  }
}

static std::vector<unsigned short> fileEntry(unsigned short leaderVDA) {
  const unsigned short length = 8;
  return {(unsigned short) (FILE_TYPE | length), 0x0000, 0x1234, 1, 0, leaderVDA, 0x0341, 0x422E};
}

static std::vector<int> leaderVDAsOf(SysDir sysDir) {
  std::vector<int> vdas;
  while (sysDir.hasNext()) {
    vdas.push_back(sysDir.next().leader().vda());
  }
  return vdas;
}

static std::vector<unsigned short> concatenated(const std::vector<std::vector<unsigned short>>& entries) {
  std::vector<unsigned short> words;
  for (const std::vector<unsigned short>& entry : entries) {
    words.insert(words.end(), entry.begin(), entry.end());
  }
  return words;
}

TEST_CASE("SysDir reads the files of the system directory, whose leader page is at virtual disk address 1, in the order of its DV entries: type in the 6 high bits of the first word, 1 for a file, length in words in the 10 low bits, the leader page's address in word 5") {
  DiskPackFake pack;
  writeSysDir(pack, {2}, concatenated({fileEntry(100), fileEntry(300), fileEntry(200)}));
  CHECK(leaderVDAsOf(SysDir(&pack)) == std::vector<int>({100, 300, 200}));
}

TEST_CASE("SysDir skips the free entries, by their length") {
  DiskPackFake                      pack;
  const std::vector<unsigned short> freeEntry = {(unsigned short) (FREE_TYPE | 3), 0x1234, 0x5678};
  writeSysDir(pack, {2}, concatenated({freeEntry, fileEntry(100), freeEntry}));
  CHECK(leaderVDAsOf(SysDir(&pack)) == std::vector<int>({100}));
}

TEST_CASE("SysDir reads entries that cross from one data page into the next") {
  DiskPackFake                pack;
  std::vector<unsigned short> words = {(unsigned short) (FREE_TYPE | (PAGE_WORDS - 3))};
  words.resize(PAGE_WORDS - 3, 0);
  words = concatenated({words, fileEntry(100), fileEntry(200)});
  writeSysDir(pack, {2, 50}, words);
  CHECK(leaderVDAsOf(SysDir(&pack)) == std::vector<int>({100, 200}));
}

TEST_CASE("SysDir ends at an entry of length 0") {
  DiskPackFake pack;
  writeSysDir(pack, {2}, concatenated({fileEntry(100), {FILE_TYPE}, fileEntry(200)}));
  CHECK(leaderVDAsOf(SysDir(&pack)) == std::vector<int>({100}));
}
