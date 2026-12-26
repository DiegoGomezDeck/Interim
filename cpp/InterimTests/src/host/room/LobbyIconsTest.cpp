#include "doctest.h"

#include "NamedSnapshot.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "room/LobbyIcons.hpp"

#include <string>
#include <vector>


static const std::vector<NamedSnapshot> NONE_READY;

static std::vector<std::string> titlesOf(const std::string& json, const std::vector<NamedSnapshot>& ready = NONE_READY) {
  std::vector<std::string> titles;
  for (const LobbyIcon& icon : LobbyIcons::of(RoomJSON::read("x.json", json), ready)) {
    titles.push_back(icon.title());
  }
  return titles;
}

TEST_CASE("LobbyIcons gives a run that says nothing of itself no icon") {
  CHECK(titlesOf("{\"drive0\": null}").empty());
}

TEST_CASE("LobbyIcons gives Sound to a run with a loudspeaker in its utility port and to one that plays through the audio DAC") {
  CHECK(titlesOf("{\"utilityPort\": \"loudspeaker\", \"drive0\": null}") == std::vector<std::string>{"Sound"});
  CHECK(titlesOf("{\"playsAudioDAC\": true, \"drive0\": null}") == std::vector<std::string>{"Sound"});
}

TEST_CASE("LobbyIcons gives Printer to a run with a Dover and to one with a HyType printer") {
  CHECK(titlesOf("{\"printer\": \"dover\", \"drive0\": null}") == std::vector<std::string>{"Printer"});
  CHECK(titlesOf("{\"utilityPort\": \"hytype\", \"drive0\": null}") == std::vector<std::string>{"Printer"});
}

TEST_CASE("LobbyIcons gives a room the icons of all its Altos, each once and always in the same order") {
  CHECK(titlesOf("{\"machines\": [{\"label\": \"One\", \"printer\": \"dover\", \"drive0\": null}, {\"label\": \"Two\", \"playsAudioDAC\": true, \"drive0\": null}, {\"label\": \"Three\", \"utilityPort\": \"loudspeaker\", \"drive0\": null}]}") ==
        std::vector<std::string>{"Sound", "Printer"});
}

TEST_CASE("LobbyIcons gives a run the icon of its topic before Sound") {
  CHECK(titlesOf("{\"topics\": [\"smalltalk\"], \"playsAudioDAC\": true, \"drive0\": null}") == std::vector<std::string>{"Smalltalk", "Sound"});
  CHECK(titlesOf("{\"topics\": [\"demos\"], \"drive0\": null}") == std::vector<std::string>{"Demos"});
  CHECK(titlesOf("{\"topics\": [\"games\"], \"utilityPort\": \"loudspeaker\", \"drive0\": null}") == std::vector<std::string>{"Games", "Sound"});
}

TEST_CASE("LobbyIcons gives a room the icons of all its topics, in the order of RunTopic, however it lists them") {
  CHECK(titlesOf("{\"topics\": [\"network\", \"games\"], \"machines\": [{\"label\": \"One\", \"drive0\": null}]}") == std::vector<std::string>{"Games", "Network"});
}

TEST_CASE("LobbyIcons gives Ready to use, first, to a room with a snapshot to start from, and not to one whose snapshots are not there") {
  const std::string named = "{\"topics\": [\"games\"], \"drive0\": null, \"snapshots\": [{\"label\": \"Ready\", \"file\": \"snapshots/ready.snapshot\"}]}";
  CHECK(titlesOf(named, RoomJSON::read("x.json", named).snapshots()) == std::vector<std::string>{"Ready to use", "Games"});
  CHECK(titlesOf(named) == std::vector<std::string>{"Games"});
}

TEST_CASE("LobbyIcons gives no icon to an entry of the Encyclopedia, whose link the card has already") {
  CHECK(titlesOf("{\"entry\": \"pygmalion\", \"topics\": [\"smalltalk\"], \"drive0\": null}") == std::vector<std::string>{"Smalltalk"});
}

TEST_CASE("LobbyIcon has a name of its own, by which each host knows its drawing") {
  CHECK(LobbyIcon::sound().name() == "sound");
  CHECK(LobbyIcon::printer().name() == "printer");
  CHECK(LobbyIcon::of(RunTopic("games", "Games")).name() == "games");
  CHECK(LobbyIcon::ready().name() == "ready");
  CHECK(LobbyIcon::encyclopedia().name() == "encyclopedia");
}
