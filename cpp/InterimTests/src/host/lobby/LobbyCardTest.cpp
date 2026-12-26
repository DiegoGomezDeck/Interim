#include "fakes/ResourceFilesFake.hpp"
#include "RoomJSON.hpp"
#include "lobby/LobbyCard.hpp"

#include "doctest.h"

#include <string>
#include <vector>


static const std::string ROOT       = "app";
static const std::string RESTRICTED = "app/restricted";
static const ResourceFilesFake NOTHING;
static const std::string GAMES      = "{\"name\": \"Games\", \"description\": \"Alto games\", \"topics\": [\"games\"], \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}";
static const std::string TWO        = "{\"name\": \"Two\", \"machines\": [{\"label\": \"101\", \"drive0\": \"disks/games.dsk\"}, {\"label\": \"102\", \"printer\": \"dover\", \"drive0\": null}], "
                                      "\"snapshots\": [{\"label\": \"Ready\", \"file\": \"snapshots/ready.snapshot\"}]}";

static LobbyCard gamesWith(const ResourceFilesFake& files) {
  return LobbyCard::ofRun(RoomJSON::read("games.json", GAMES), ROOT, RESTRICTED, &files);
}

static LobbyCard twoWith(const ResourceFilesFake& files) {
  return LobbyCard::ofRoom(RoomJSON::read("two.json", TWO), ROOT, RESTRICTED, &files);
}

static std::vector<std::string> titlesOf(const LobbyCard& card) {
  std::vector<std::string> titles;
  for (const LobbyIcon& icon : card.icons()) {
    titles.push_back(icon.title());
  }
  return titles;
}

TEST_CASE("LobbyCard of a run says its name and its description, and its Alto, its control RAM and its packs apart") {
  const LobbyCard card = gamesWith(NOTHING);
  CHECK(card.name() == "Games");
  CHECK(card.description() == "Alto games");
  CHECK(card.details() == std::vector<std::string>{"Alto II XM", "1K control RAM", "drive 0: games.dsk"});
  CHECK(titlesOf(card) == std::vector<std::string>{"Games"});
}

TEST_CASE("LobbyCard of a room says how many Altos it has and the label of each, and is ready to use when its snapshot is there") {
  ResourceFilesFake files;
  CHECK(twoWith(files).altoCount() == 2);
  CHECK(twoWith(files).altos() == "2 Altos");
  CHECK(twoWith(files).details() == std::vector<std::string>{"101", "102"});
  CHECK(titlesOf(twoWith(files)) == std::vector<std::string>{"Printer"});
  files.add("app/restricted/snapshots/ready.snapshot");
  CHECK(titlesOf(twoWith(files)) == std::vector<std::string>{"Ready to use", "Printer"});
}

TEST_CASE("LobbyCard of a run counts no Altos") {
  CHECK(gamesWith(NOTHING).altoCount() == 0);
  CHECK(gamesWith(NOTHING).altos().empty());
}

TEST_CASE("LobbyCard of a run is ready to use when the snapshot its file names is there") {
  const Room        drawn = RoomJSON::read("drawn.json", "{\"drive0\": null, \"snapshots\": [{\"label\": \"Drawn\", \"file\": \"snapshots/drawn.snapshot\"}]}");
  ResourceFilesFake files;
  CHECK(titlesOf(LobbyCard::ofRun(drawn, ROOT, RESTRICTED, &files)).empty());
  files.add("app/restricted/snapshots/drawn.snapshot");
  CHECK(titlesOf(LobbyCard::ofRun(drawn, ROOT, RESTRICTED, &files)) == std::vector<std::string>{"Ready to use"});
}

TEST_CASE("LobbyCard has the backport label of its run or its room, and none when the program was written for the Alto") {
  const Room tex = RoomJSON::read("tex.json", "{\"backport\": \"partial\", \"drive0\": null}");
  CHECK(LobbyCard::ofRun(tex, ROOT, RESTRICTED, &NOTHING).backportLabel() == "Partial backport");
  CHECK(twoWith(NOTHING).backportLabel().empty());
}

TEST_CASE("LobbyCard has the entry of the Encyclopedia of its run or its room, and none when nobody wrote one") {
  const Room pygmalion = RoomJSON::read("pygmalion.json", "{\"entry\": \"pygmalion\", \"drive0\": null}");
  CHECK(LobbyCard::ofRun(pygmalion, ROOT, RESTRICTED, &NOTHING).entry() == "pygmalion");
  CHECK(twoWith(NOTHING).entry().empty());
}

TEST_CASE("LobbyCard is available, with nothing to note, when every pack is there") {
  ResourceFilesFake files;
  files.add("app/restricted/disks/games.dsk");
  CHECK(gamesWith(files).isAvailable());
  CHECK(gamesWith(files).note() == "");
}

TEST_CASE("LobbyCard that lacks a pack notes how to get it, and explains it to who chooses it") {
  const LobbyCard card = gamesWith(NOTHING);
  CHECK_FALSE(card.isAvailable());
  CHECK(card.note() == "Not in the app: ./fetch-resources.sh, then build again");
  CHECK(card.explanation() == "The app was built without games.dsk.\n\nRun ./fetch-resources.sh and, when it ends, build the app again.");
}

TEST_CASE("LobbyCard has the path of its screenshot, outside the restricted resources, only when it is there") {
  ResourceFilesFake files;
  CHECK_FALSE(gamesWith(files).hasScreenshot());
  files.add("app/screenshots/games.png");
  CHECK(gamesWith(files).hasScreenshot());
  CHECK(gamesWith(files).screenshot() == "app/screenshots/games.png");
}

TEST_CASE("LobbyCard has the background color its run or its room says") {
  const LobbyCard paper = LobbyCard::ofRun(RoomJSON::read("paper.json", "{\"backgroundColor\": \"#f3ead2\", \"drive0\": null}"), ROOT, RESTRICTED, &NOTHING);
  CHECK(paper.background().color() == "#f3ead2");
  CHECK_FALSE(gamesWith(NOTHING).background().hasColor());
}
