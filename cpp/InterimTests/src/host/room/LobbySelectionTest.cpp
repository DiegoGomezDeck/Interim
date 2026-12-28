#include "doctest.h"

#include "NamedSnapshot.hpp"
#include "RoomJSON.hpp"
#include "room/LobbySelection.hpp"

#include <string>
#include <vector>


static const std::string PINBALL  = "{\"label\": \"pinball\", \"text\": \"pinball\"}";
static const std::string MAZE     = "{\"label\": \"Maze War\", \"text\": \"MazeWar\"}";
static const std::string GAMES    = "{\"name\": \"Games\", \"description\": \"Alto games disk\", \"topics\": [\"games\"], \"utilityPort\": \"loudspeaker\", \"commands\": [" + MAZE + ", " + PINBALL + "], \"drive0\": null}";
static const std::string MAIL     = "{\"name\": \"Mail\", \"description\": \"Laurel over the cable\", \"featured\": true, \"topics\": [\"network\", \"office\"], \"machines\": [{\"label\": \"One\", \"drive0\": null}]}";
static const std::string ST_76    = "{\"name\": \"Smalltalk-76\", \"description\": \"What Jobs saw\", \"featured\": true, \"topics\": [\"smalltalk\", \"programming\"], \"drive0\": null}";
static const int         GAMES_AT = 0;

static LobbyEntry entryOf(const std::string& json) {
  return LobbyEntry(RoomJSON::read("x.json", json), {});
}

static LobbySelection lobby() {
  return LobbySelection({ entryOf(GAMES), entryOf(MAIL), entryOf(ST_76) });
}

static std::vector<int> shownBy(const LobbySelection& selection) {
  std::vector<int> shown;
  for (int card = 0; card < 3; card++) {
    if (selection.shows(card)) {
      shown.push_back(card);
    }
  }
  return shown;
}

static std::vector<std::string> titlesOf(const std::vector<LobbyIcon>& icons) {
  std::vector<std::string> titles;
  for (const LobbyIcon& icon : icons) {
    titles.push_back(icon.title());
  }
  return titles;
}

TEST_CASE("LobbySelection starts on the Highlights, the featured cards") {
  const LobbySelection selection = lobby();
  CHECK(selection.filter() == "highlights");
  CHECK(shownBy(selection) == std::vector<int>{1, 2});
}

TEST_CASE("LobbySelection offers Highlights, All and then each icon that some card has, in the order of the icons") {
  CHECK(titlesOf(lobby().filters()) == std::vector<std::string>{"Highlights", "All", "Smalltalk", "Games", "Office", "Network", "Programming", "Sound"});
}

TEST_CASE("LobbySelection offers Ready to use when a card has a snapshot to start from") {
  const LobbySelection selection({ LobbyEntry(RoomJSON::read("x.json", GAMES), std::vector<NamedSnapshot>({ NamedSnapshot("Ready", "Ready", "snapshots/ready.snapshot", "") })) });
  CHECK(titlesOf(selection.filters()) == std::vector<std::string>{"All", "Ready to use", "Games", "Sound"});
}

TEST_CASE("LobbySelection offers Encyclopedia before the topics when a card has an entry in it, and shows with it only the cards that have one") {
  LobbySelection selection({ entryOf(GAMES), entryOf("{\"entry\": \"pygmalion\", \"topics\": [\"smalltalk\"], \"drive0\": null}"), entryOf("{\"entry\": \"laurel\", \"machines\": [{\"label\": \"One\", \"drive0\": null}]}") });
  CHECK(titlesOf(selection.filters()) == std::vector<std::string>{"All", "Encyclopedia", "Smalltalk", "Games", "Sound"});
  selection.choose("encyclopedia");
  CHECK(shownBy(selection) == std::vector<int>{1, 2});
}

TEST_CASE("LobbySelection shows the cards with the icon chosen, or all of them") {
  LobbySelection selection = lobby();
  selection.choose("games");
  CHECK(selection.filter() == "games");
  CHECK(shownBy(selection) == std::vector<int>{0});
  selection.choose("programming");
  CHECK(shownBy(selection) == std::vector<int>{2});
  selection.choose("all");
  CHECK(shownBy(selection) == std::vector<int>{0, 1, 2});
}

TEST_CASE("LobbySelection with no featured card starts on All and offers no Highlights") {
  const LobbySelection selection({ entryOf(GAMES) });
  CHECK(selection.filter() == "all");
  CHECK(selection.shows(GAMES_AT));
  CHECK(titlesOf(selection.filters()) == std::vector<std::string>{"All", "Games", "Sound"});
}

TEST_CASE("LobbySelection finds a text in the name or the description of a card, in capitals or not") {
  LobbySelection selection = lobby();
  selection.search("smallTALK");
  CHECK(shownBy(selection) == std::vector<int>{2});
  selection.search("laurel");
  CHECK(shownBy(selection) == std::vector<int>{1});
  CHECK(selection.commandFoundIn(1) == "");
}

TEST_CASE("LobbySelection finds a text in the commands of a card, and says in which") {
  LobbySelection selection = lobby();
  selection.search("Pinball");
  CHECK(shownBy(selection) == std::vector<int>{GAMES_AT});
  CHECK(selection.commandFoundIn(GAMES_AT) == "pinball");
  selection.search("mazewar");
  CHECK(selection.commandFoundIn(GAMES_AT) == "Maze War");
}

TEST_CASE("LobbySelection finds the words of a text in any order, some in the name and some in a command, and nothing when one is missing") {
  LobbySelection selection = lobby();
  selection.search("  pinball   games ");
  CHECK(shownBy(selection) == std::vector<int>{GAMES_AT});
  CHECK(selection.commandFoundIn(GAMES_AT) == "pinball");
  selection.search("pinball laurel");
  CHECK(shownBy(selection).empty());
}

TEST_CASE("LobbySelection says no command when no text is searched, nor when the name already has it") {
  LobbySelection selection = lobby();
  CHECK(selection.commandFoundIn(GAMES_AT) == "");
  selection.search("a");
  CHECK(selection.commandFoundIn(GAMES_AT) == "");
}

TEST_CASE("LobbySelection searches All from the Highlights, and goes back to them once the text is empty") {
  LobbySelection selection = lobby();
  selection.search("pinball");
  CHECK(selection.filter() == "all");
  selection.search("  ");
  CHECK(selection.filter() == "highlights");
  CHECK(shownBy(selection) == std::vector<int>{1, 2});
}

TEST_CASE("LobbySelection searches in the icon chosen, before or after the text") {
  LobbySelection selection = lobby();
  selection.choose("network");
  selection.search("pinball");
  CHECK(selection.filter() == "network");
  CHECK(shownBy(selection).empty());
  selection.choose("games");
  CHECK(selection.text() == "pinball");
  CHECK(shownBy(selection) == std::vector<int>{0});
}

TEST_CASE("LobbySelection forgets the text when the Highlights are chosen") {
  LobbySelection selection = lobby();
  selection.search("pinball");
  selection.choose("highlights");
  CHECK(selection.text() == "");
  CHECK(shownBy(selection) == std::vector<int>{1, 2});
}
