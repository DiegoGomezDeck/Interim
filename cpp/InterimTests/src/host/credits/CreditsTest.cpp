#include "doctest.h"

#include "credits/Credits.hpp"

#include <algorithm>
#include <set>
#include <string>
#include <vector>


static bool isWebLink(const std::string& link) {
  return link.rfind("https://", 0) == 0 || link.rfind("http://", 0) == 0;
}

TEST_CASE("Credits names who wrote, preserved and published the Alto's PROMs, packs and manuals") {
  std::vector<std::string> names;
  for (const Credit& credit : Credits::all()) {
    names.push_back(credit.name());
  }
  CHECK(names == std::vector<std::string>({ "Xerox PARC", "Computer History Museum", "Computer History Museum: PARC archive", "Bitsavers: PROMs and packs", "Bitsavers: manuals and schematics",
                                            "alto_files", "ContrAlto 2", "ContrAlto", "palo", "altorb" }));
}

TEST_CASE("Credits tells what each one gave and links to a site of its own") {
  std::set<std::string> links;
  for (const Credit& credit : Credits::all()) {
    CAPTURE(credit.name());
    CHECK_FALSE(credit.contribution().empty());
    CHECK(isWebLink(credit.link()));
    CHECK(links.insert(credit.link()).second);
  }
}

TEST_CASE("Credits introduces the sites as where the PROMs and packs are downloaded from") {
  CHECK(Credits::introduction().find("download") != std::string::npos);
}

TEST_CASE("The credit of the PARC archive sends to where each pack comes from, which names every pack, so that a new one adds nothing here") {
  const std::vector<Credit> credits = Credits::all();
  const auto                archive = std::find_if(credits.begin(), credits.end(), [](const Credit& credit) { return credit.name() == "Computer History Museum: PARC archive"; });
  REQUIRE(archive != credits.end());
  CHECK(archive->contribution().find("below, where each pack comes from") != std::string::npos);
}
