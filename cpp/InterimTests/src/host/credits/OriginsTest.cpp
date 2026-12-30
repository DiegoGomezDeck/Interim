#include "doctest.h"

#include "RoomJSON.hpp"
#include "credits/Credits.hpp"
#include "credits/Origins.hpp"

#include <set>
#include <string>
#include <vector>


static std::set<std::string> creditedSites() {
  std::set<std::string> sites;
  for (const Credit& credit : Credits::all()) {
    sites.insert(credit.name());
  }
  return sites;
}

static std::vector<std::string> namesOf(const std::vector<Origin>& origins) {
  std::vector<std::string> names;
  for (const Origin& origin : origins) {
    names.push_back(origin.name());
  }
  return names;
}

TEST_CASE("Origins tells of each pack and of the PROMs, once each, which of the credited sites it comes from, how, and links to it") {
  const std::set<std::string> sites = creditedSites();
  std::set<std::string>       names;
  for (const Origin& origin : Origins::all()) {
    CAPTURE(origin.name());
    CHECK(names.insert(origin.name()).second);
    CHECK(sites.count(origin.site()) == 1);
    CHECK_FALSE(origin.account().empty());
    CHECK(origin.link().rfind("http", 0) == 0);
  }
}

TEST_CASE("Origins of a room are those of the packs of its Altos, each once, and then those of the PROMs of its Altos") {
  const Room room = RoomJSON::read("x.json", "{\"machines\": ["
                                             "{\"label\": \"One\", \"drive0\": \"disks/diablo/good/Mesa5-DP0.dsk44\", \"drive1\": \"disks/diablo/good/Mesa5-DP1.dsk44\"}, "
                                             "{\"label\": \"Two\", \"drive0\": \"disks/diablo/good/Mesa5-DP0.dsk44\", \"trident0\": \"disks/trident/spruce-server.dsk300\"}, "
                                             "{\"label\": \"Three\", \"system\": \"Alto I\", \"drive0\": \"disks/diablo/good/gypsy.dsk\"}]}");
  CHECK(namesOf(Origins::of(room)) == std::vector<std::string>({ "Mesa5-DP0.dsk44", "Mesa5-DP1.dsk44", "spruce-server.dsk300", "gypsy.dsk", "PROMs of the Alto II XM", "PROMs of the Alto I" }));
}

TEST_CASE("Origins of a room leave out the blank packs and those it does not know, as the ones of the user") {
  const Room room = RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": \"from-your-computer/0-0.dsk\", \"drive1\": null, \"trident0\": \"blank T-80\"}]}");
  CHECK(namesOf(Origins::of(room)) == std::vector<std::string>({ "PROMs of the Alto II XM" }));
}

TEST_CASE("Origins of a room leave out the PROMs of an Alto with ROMs of its own, which come from Interim") {
  const Room own  = RoomJSON::read("x.json", "{\"roms\": \"roms/sieve\", \"drive0\": null}");
  const Room both = RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"roms\": \"roms/sieve\", \"drive0\": null}, {\"label\": \"Two\", \"system\": \"Alto I\", \"drive0\": null}]}");
  CHECK(Origins::of(own).empty());
  CHECK(namesOf(Origins::of(both)) == std::vector<std::string>({ "PROMs of the Alto I" }));
}
