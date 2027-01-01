#include "doctest.h"

#include "BlankTridentPack.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "credits/Origins.hpp"
#include "demos/CommittedRuns.hpp"
#include "files/RunFolderFiles.hpp"

#include <algorithm>
#include <iterator>
#include <set>
#include <string>
#include <vector>


static const std::string BLANK_DIABLO = "disks/diablo/good/blank.dsk";

static bool isBlank(const std::string& pack) {
  return pack == BLANK_DIABLO || BlankTridentPack::isNamed(pack);
}

static void addPacksOf(const Run& run, std::set<std::string>* packs) {
  std::vector<std::string> named = run.tridents();
  named.push_back(run.drive0());
  named.push_back(run.drive1());
  for (const std::string& pack : named) {
    if (!pack.empty() && !isBlank(pack)) {
      packs->insert(pack);
    }
  }
}

static std::set<std::string> packsOfTheDemos() {
  std::set<std::string> packs;
  const RunFolderFiles  runs(CommittedRuns::runFolder());
  const RunCatalogue    catalogue(&runs);
  for (int index = 0; index < catalogue.size(); index++) {
    addPacksOf(catalogue.run(index), &packs);
  }
  const RunFolderFiles rooms(CommittedRuns::roomFolder());
  for (const std::string& file : rooms.fileNames()) {
    const Room room = RoomJSON::read(file, rooms.text(file));
    for (int machine = 0; machine < room.size(); machine++) {
      addPacksOf(room.machine(machine).run(), &packs);
    }
  }
  return packs;
}

static std::set<std::string> packsWithAnOrigin() {
  std::set<std::string> packs;
  for (const Origin& origin : Origins::packs()) {
    packs.insert(origin.path());
  }
  return packs;
}

static std::vector<std::string> onesNotIn(const std::set<std::string>& others, const std::set<std::string>& packs) {
  std::vector<std::string> left;
  std::set_difference(packs.begin(), packs.end(), others.begin(), others.end(), std::back_inserter(left));
  return left;
}

TEST_CASE("Origins says where every pack of the runs and rooms comes from, but for the blank ones, and of no other") {
  const std::set<std::string> used = packsOfTheDemos();
  const std::set<std::string> told = packsWithAnOrigin();
  for (const std::string& pack : onesNotIn(told, used)) {
    FAIL_CHECK("no origin for " << pack);
  }
  for (const std::string& pack : onesNotIn(used, told)) {
    FAIL_CHECK("no run or room uses " << pack);
  }
  CHECK_FALSE(used.empty());
}
