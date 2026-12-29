#include "doctest.h"

#include "help/HelpTurns.hpp"

#include <string>
#include <vector>


static const std::vector<std::string> LABELS = { "Host 1: Gateway", "101: Alan" };
static const std::string              ROOM   = "<p>Mail.</p>\n"
                                               "<ol>\n"
                                               "  <li data-machine=\"0\" data-turn=\"Install it and start it.\"><h3>Install</h3><p><code class=\"type\">Install</code></p></li>\n"
                                               "  <li data-machine=\"0\"><h3>Start</h3></li>\n"
                                               "  <li data-machine=\"1\" data-turn=\"Sign in.\"><h3>Login</h3><p><code class=\"type\">Login</code></p></li>\n"
                                               "</ol>\n"
                                               "<p>Now write.</p>";

static const std::string NO_TURNS   = "<p>Go.</p>\n<ol>\n  <li><h3>Type</h3><code class=\"type\">Ftp</code></li>\n</ol>";
static const std::string FTP_BUTTON = "<button type=\"button\" class=\"type\" data-machine=\"0\" data-typed=\"Ftp&#13;\">Type <code>Ftp</code></button>";

TEST_CASE("HelpTurns has a turn for each step that says what its Alto does then, with the steps up to the next turn") {
  const HelpTurns turns(ROOM, LABELS);
  REQUIRE(turns.size() == 2);
  CHECK(turns.machineOf(0) == 0);
  CHECK(turns.machineOf(1) == 1);
}

TEST_CASE("HelpTurns titles a turn with its place among all") {
  const HelpTurns turns(ROOM, LABELS);
  CHECK(turns.titleOf(0) == "Turn 1 of 2");
  CHECK(turns.titleOf(1) == "Turn 2 of 2");
}

TEST_CASE("HelpTurns shows in the text of the room a button for each turn, named as its Alto, and what it does, with no step, and leaves the rest as it is") {
  CHECK(HelpTurns(ROOM, LABELS).room() == "<p>Mail.</p>\n"
                                          "<ol class=\"turns\">\n"
                                          "<li><button type=\"button\" class=\"turn\" data-turn=\"0\" data-machine=\"0\">Host 1: Gateway</button> <span>Install it and start it.</span></li>\n"
                                          "<li><button type=\"button\" class=\"turn\" data-turn=\"1\" data-machine=\"1\">101: Alan</button> <span>Sign in.</span></li>\n"
                                          "</ol>\n"
                                          "<p>Now write.</p>");
}

TEST_CASE("HelpTurns shows the steps of a turn with their commands as buttons and without the name of the Alto, and then the button of the next turn") {
  CHECK(HelpTurns(ROOM, LABELS).stepsOf(0) == "<ol class=\"steps\">\n"
                                              "  <li data-machine=\"0\"><h3>Install</h3><p><button type=\"button\" class=\"type\" data-machine=\"0\" data-typed=\"Install&#13;\">Type <code>Install</code></button></p></li>\n"
                                              "  <li data-machine=\"0\"><h3>Start</h3></li>\n"
                                              "</ol>\n"
                                              "<button type=\"button\" class=\"turn next\" data-turn=\"1\" data-machine=\"1\">Next: 101: Alan</button>");
}

TEST_CASE("HelpTurns has no button after the steps of the last turn") {
  CHECK(HelpTurns(ROOM, LABELS).stepsOf(1) == "<ol class=\"steps\">\n"
                                              "  <li data-machine=\"1\"><h3>Login</h3><p><button type=\"button\" class=\"type\" data-machine=\"1\" data-typed=\"Login&#13;\">Type <code>Login</code></button></p></li>\n"
                                              "</ol>");
}

TEST_CASE("HelpTurns escapes the name of an Alto in its button") {
  CHECK(HelpTurns(ROOM, { "A & <B>", "C" }).room().find("data-machine=\"0\">A &amp; &lt;B></button>") != std::string::npos);
}

TEST_CASE("HelpTurns of a room of several Altos whose text has no turns has none, and shows the text whole, with its steps") {
  const HelpTurns turns(NO_TURNS, LABELS);
  CHECK(turns.size() == 0);
  CHECK(turns.room() == "<p>Go.</p>\n<ol>\n  <li><h3>Type</h3>" + FTP_BUTTON + "</li>\n</ol>");
}

TEST_CASE("HelpTurns of the only Alto of a room has its steps, numbered and with no turn after them, and the text of the room has them too") {
  const HelpTurns turns(NO_TURNS, { "Alto II" });
  REQUIRE(turns.size() == 1);
  CHECK(turns.machineOf(0) == 0);
  CHECK(turns.titleOf(0) == "Steps");
  CHECK(turns.stepsOf(0) == "<ol>\n  <li><h3>Type</h3>" + FTP_BUTTON + "</li>\n</ol>");
  CHECK(turns.room() == "<p>Go.</p>\n" + turns.stepsOf(0));
}

TEST_CASE("HelpTurns of the only Alto of a room has none when its text has no steps") {
  CHECK(HelpTurns("<p>Go.</p>", { "Alto II" }).size() == 0);
}

TEST_CASE("HelpTurns tells in the cards of several Altos all that the help of the room says") {
  const HelpTurns turns(ROOM, LABELS);
  CHECK(turns.inTheCards() == turns.whole());
}

TEST_CASE("HelpTurns tells in the card of the only Alto its steps and the commands already typed in the snapshot, and not the rest of the text") {
  const HelpTurns turns(NO_TURNS + "\n<p><code class=\"type\">Bravo</code></p>\n<details class=\"skipped\"><code class=\"skipped\">Install</code></details>", { "Alto II" });
  CHECK(turns.inTheCards().find("Ftp") != std::string::npos);
  CHECK(turns.inTheCards().find("<code class=\"skipped\">Install</code>") != std::string::npos);
  CHECK(turns.inTheCards().find("Bravo") == std::string::npos);
}

TEST_CASE("HelpTurns names the Alto of each step folded after the turns") {
  const HelpTurns turns("<ol>\n  <li data-machine=\"0\" data-turn=\"Write.\">\n  </li>\n</ol>\n<details><ol>\n  <li data-machine=\"1\">\n    <h3>Start</h3>\n  </li>\n</ol></details>", { "Alan", "Adele" });
  CHECK(turns.size() == 1);
  CHECK(turns.room().find("<h3><b class=\"machine\">Adele</b> Start</h3>") != std::string::npos);
}
