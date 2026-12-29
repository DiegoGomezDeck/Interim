#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/RunFolderFake.hpp"
#include "panels/TurnGuide.hpp"

#include <string>


static const std::string DEMO  = "rooms/mail.json";
static const std::string MAIL  = R"json({"name": "Mail", "machines": [{"label": "101", "drive0": null, "commands": [{"label": "Mail", "text": "Laurel"}]}, {"label": "102", "drive0": null, "commands": [{"label": "FTP", "text": "Ftp"}]}, {"label": "103", "drive0": null}]})json";
static const std::string ONE   = R"json({"name": "One", "machines": [{"label": "101", "drive0": null, "commands": [{"label": "Mail", "text": "Laurel"}]}]})json";
static const std::string TURNS = "<ol>\n"
                                 "  <li data-machine=\"1\" data-turn=\"Start FTP.\"><code class=\"type\">Ftp</code></li>\n"
                                 "  <li data-machine=\"0\" data-turn=\"Read it.\">Click the message.</li>\n"
                                 "  <li data-machine=\"1\" data-turn=\"Stop FTP.\">Press Quit.</li>\n"
                                 "</ol>";

static const std::string FTP_FIRST = "<ol>\n"
                                     "  <li data-machine=\"1\" data-turn=\"Start FTP.\"><code class=\"type\">Ftp</code></li>\n"
                                     "  <li data-machine=\"1\" data-turn=\"Stop FTP.\">Press Quit.</li>\n"
                                     "  <li data-machine=\"0\" data-turn=\"Read it.\">Click the message.</li>\n"
                                     "</ol>";

static TurnGuide guideOf(const std::string& room, const std::string& text) {
  static RunFolderFake help;
  help = RunFolderFake();
  help.add("rooms/mail.html", text);
  return TurnGuide(&help, RoomJSON::read("mail.json", room), DEMO);
}

static bool contains(const std::string& html, const std::string& part) {
  return html.find(part) != std::string::npos;
}

TEST_CASE("TurnGuide guides the Altos of a room that have a turn in its help") {
  const TurnGuide guide = guideOf(MAIL, TURNS);
  CHECK(guide.guides(0));
  CHECK(guide.guides(1));
  CHECK_FALSE(guide.guides(2));
}

TEST_CASE("TurnGuide guides no Alto of a room whose help has no turns, nor of one with no help") {
  const RunFolderFake empty;
  CHECK_FALSE(guideOf(MAIL, "<ol><li>Look.</li></ol>").guides(0));
  CHECK_FALSE(TurnGuide(&empty, RoomJSON::read("mail.json", MAIL), DEMO).guides(0));
}

TEST_CASE("TurnGuide shows in the card of the only Alto its steps and the commands that they do not type, as the card of any other") {
  const TurnGuide guide = guideOf(ONE, "<ol>\n  <li><code class=\"type\">Ftp</code></li>\n</ol>\n<p><code class=\"type\">Laurel</code></p>");
  REQUIRE(guide.guides(0));
  CHECK(guide.title(0) == "Steps");
  CHECK(contains(guide.steps(0), "data-typed=\"Ftp&#13;\""));
  CHECK_FALSE(contains(guide.steps(0), "Laurel"));
  CHECK(contains(guide.moreCommands(0), "data-typed=\"Laurel&#13;\""));
}

TEST_CASE("TurnGuide shows in the card of an Alto its first turn, with its place among all") {
  const TurnGuide guide = guideOf(MAIL, TURNS);
  CHECK(guide.title(1) == "Turn 1 of 3");
  CHECK(contains(guide.steps(1), "data-typed=\"Ftp&#13;\""));
  CHECK(contains(guide.steps(1), "Next: 101"));
  CHECK(guide.title(0) == "Turn 2 of 3");
  CHECK(contains(guide.steps(0), "Click the message."));
}

TEST_CASE("TurnGuide goes to a turn, which is the one of the card of its Alto") {
  TurnGuide guide = guideOf(MAIL, TURNS);
  guide.goTo(2);
  CHECK(guide.current() == 2);
  CHECK(guide.machineOf(2) == 1);
  CHECK(guide.title(1) == "Turn 3 of 3");
}

TEST_CASE("TurnGuide shows in the card of another Alto its next turn, or its last one when none is left") {
  TurnGuide guide = guideOf(MAIL, TURNS);
  guide.goTo(1);
  CHECK(guide.title(1) == "Turn 3 of 3");
  guide.goTo(2);
  CHECK(guide.title(0) == "Turn 2 of 3");
}

TEST_CASE("TurnGuide keeps in the card of an Alto that did all its turns the last of them") {
  TurnGuide guide = guideOf(MAIL, FTP_FIRST);
  guide.goTo(2);
  CHECK(guide.title(1) == "Turn 2 of 3");
  CHECK(contains(guide.steps(1), "Press Quit."));
}

TEST_CASE("TurnGuide ignores a turn the help does not have") {
  TurnGuide guide = guideOf(MAIL, TURNS);
  CHECK(guide.has(2));
  CHECK_FALSE(guide.has(3));
  CHECK_FALSE(guide.has(-1));
}

TEST_CASE("TurnGuide gives the commands of an Alto that no step types, and nothing when there are none") {
  const RunFolderFake empty;
  const TurnGuide     guide = guideOf(MAIL, TURNS);
  CHECK(contains(guide.moreCommands(0), "data-typed=\"Laurel&#13;\""));
  CHECK(guide.moreCommands(1) == "");
  CHECK(TurnGuide(&empty, RoomJSON::read("mail.json", MAIL), DEMO).moreCommands(0) == "");
}

TEST_CASE("TurnGuide of a room started from a snapshot has only the turns left in it") {
  RunFolderFake help;
  help.add("rooms/mail.html", "<ol>\n  <li data-skipped=\"ready\" data-machine=\"1\" data-turn=\"Start FTP.\">\n  </li>\n  <li data-machine=\"0\" data-turn=\"Read it.\">\n  </li>\n</ol>");
  const TurnGuide guide(&help, RoomJSON::read("mail.json", MAIL), DEMO, "snapshots/ready.snapshot");
  CHECK(guide.title(0) == "Turn 1 of 1");
  CHECK_FALSE(guide.guides(1));
}
