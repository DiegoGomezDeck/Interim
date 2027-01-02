#include "doctest.h"

#include "NamedSnapshot.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/RunFolderFake.hpp"
#include "help/HelpPage.hpp"
#include "help/SnapshotNotes.hpp"

#include <string>


static const std::string TWO = R"json({"name": "Two", "help": "Type `<Ftp>` & wait.", "machines": [{"label": "101", "drive0": null}, {"label": "102", "drive0": null}]})json";

static bool contains(const std::string& html, const std::string& part) {
  return html.find(part) != std::string::npos;
}

static std::string helpOf(const std::string& file) {
  RunFolderFake help;
  help.add("rooms/two.html", "<details data-include=\"disks\"></details>\n<ol><li data-machine=\"1\"><h3>Start</h3><code class=\"type\">Ftp</code></li></ol>");
  help.add("shared/disks.html", "<summary>Disks</summary>");
  return HelpPage(&help).of(RoomJSON::read(file, TWO), "rooms/" + file);
}

TEST_CASE("HelpPage is the help text of a room with its shared sections, each step with the label of its Alto and each command as a button") {
  const std::string html = helpOf("two.json");
  CHECK(contains(html, "<summary>Disks</summary>"));
  CHECK(contains(html, "<b class=\"machine\">102</b>"));
  CHECK(contains(html, "data-machine=\"1\" data-typed=\"Ftp&#13;\""));
}

TEST_CASE("HelpPage is a whole page in the look of the web's panel, which lets the panel behind show through") {
  const std::string html = helpOf("two.json");
  CHECK(html.find("<!DOCTYPE html>") == 0);
  CHECK(contains(html, "<link rel=\"stylesheet\" href=\"interim.css\">"));
  CHECK(contains(html, "background: transparent"));
  CHECK(contains(html, "class=\"helpPanelPart helpText\""));
}

TEST_CASE("HelpPage says to the host, as the message type, the machine and the text of the button pressed") {
  CHECK(contains(helpOf("two.json"), "window.webkit.messageHandlers.type.postMessage({ machine: Number(button.dataset.machine), typed: button.dataset.typed })"));
}

static const std::string TURNS = "<ol>\n  <li data-machine=\"1\" data-turn=\"Start FTP.\"><code class=\"type\">Ftp</code></li>\n</ol>";
static const std::string MAIL  = R"json({"name": "Mail", "machines": [{"label": "101", "drive0": null, "commands": [{"label": "Mail", "text": "Laurel"}]}, {"label": "102", "drive0": null, "commands": [{"label": "FTP", "text": "Ftp"}]}]})json";

TEST_CASE("HelpPage of a room with turns shows their buttons, which say to the host, as the message turn, the one pressed") {
  RunFolderFake help;
  help.add("rooms/mail.html", TURNS);
  const std::string html = HelpPage(&help).of(RoomJSON::read("mail.json", MAIL), "rooms/mail.json");
  CHECK(contains(html, "data-turn=\"0\" data-machine=\"1\">102</button>"));
  CHECK_FALSE(contains(html, "data-typed"));
  CHECK_FALSE(contains(html, "More commands"));
  CHECK(contains(html, "window.webkit.messageHandlers.turn.postMessage(Number(turn.dataset.turn))"));
}

TEST_CASE("HelpPage gives as whole pages the steps of a turn and the commands of an Alto that no step types") {
  RunFolderFake help;
  help.add("rooms/mail.html", TURNS);
  const Room        room  = RoomJSON::read("mail.json", MAIL);
  const std::string steps = HelpPage(&help).stepsOf(room, "rooms/mail.json", 0);
  CHECK(steps.find("<!DOCTYPE html>") == 0);
  CHECK(contains(steps, "data-typed=\"Ftp&#13;\""));
  CHECK(contains(HelpPage(&help).moreCommandsOf(room, "rooms/mail.json", 0), "data-machine=\"0\" data-typed=\"Laurel&#13;\""));
  CHECK_FALSE(contains(HelpPage(&help).moreCommandsOf(room, "rooms/mail.json", 1), "data-typed"));
}

TEST_CASE("HelpPage of a room of one Alto ends with the commands that no step types") {
  RunFolderFake help;
  help.add("rooms/one.html", "<ol><li><code class=\"type\">Ftp</code></li></ol>");
  const Room        room = RoomJSON::read("one.json", R"json({"name": "One", "machines": [{"label": "101", "drive0": null, "commands": [{"label": "FTP", "text": "Ftp"}, {"label": "Mail", "text": "Laurel"}]}]})json");
  const std::string html = HelpPage(&help).of(room, "rooms/one.json");
  CHECK(contains(html, "<h3>More commands</h3>\n<ul class=\"moreCommands\">\n<li><span>Mail</span>"));
  CHECK_FALSE(contains(html, "<span>FTP</span>"));
}

TEST_CASE("HelpPage of a room without a help text shows the help of its JSON, its commands in code") {
  CHECK(contains(helpOf("other.json"), "<p>Type <code>&lt;Ftp></code> &amp; wait.</p>"));
}

TEST_CASE("HelpPage of a room started from a snapshot shows its notes under its help, as the plain text that whoever saved it typed") {
  const RunFolderFake help;
  const NamedSnapshot snapshot("Ready", "Ready", "ready.snapshot", "");
  const std::string   html = HelpPage(&help).of(RoomJSON::read("other.json", TWO), "rooms/other.json", snapshot, SnapshotNotes("Two <b>lines</b>\nhere", "Ada"));
  CHECK(html.find("<h3>Ready</h3><p></p><p class=\"snapshotNotes\">Two &lt;b>lines&lt;/b>\nhere\nBy Ada</p><hr>") != std::string::npos);
}

TEST_CASE("HelpPage of a room started from a snapshot shows the label and the help of the snapshot above the help of the room") {
  const RunFolderFake help;
  const NamedSnapshot snapshot("Ready & waiting", "Ready", "snapshots/ready.snapshot", "Only `<Ftp>` is left.");
  const std::string   html = HelpPage(&help).of(RoomJSON::read("other.json", TWO), "rooms/other.json", snapshot, SnapshotNotes());
  CHECK(html.find("<!DOCTYPE html>") == 0);
  CHECK(contains(html, "<h3>Ready &amp; waiting</h3><p>Only <code>&lt;Ftp></code> is left.</p><hr><p>Type <code>"));
}

static const std::string DESCRIBED = "<section class=\"description\">\n<p>A game.</p>\n<details data-include=\"history\"></details>\n</section>\n<p>Press Start.</p>";

static std::string descriptionOf(const std::string& demo, const std::string& json) {
  RunFolderFake help;
  help.add("rooms/game.html", DESCRIBED);
  help.add("shared/history.html", "<summary>History</summary>");
  return HelpPage(&help).descriptionOf(RoomJSON::read(demo, json), "rooms/" + demo);
}

TEST_CASE("HelpPage has the description of a room as a page of its own: that of its JSON, its commands in code, and that of its help text, with its shared sections") {
  const std::string html = descriptionOf("game.json", R"json({"name": "Game", "description": "With `Ftp` & more", "machines": [{"label": "101", "drive0": null}]})json");
  CHECK(html.find("<!DOCTYPE html>") == 0);
  CHECK(contains(html, "<p>With <code>Ftp</code> &amp; more</p><p>A game.</p>\n<details><summary>History</summary></details>"));
  CHECK_FALSE(contains(html, "Press Start."));
}

TEST_CASE("HelpPage of a room leaves its description to the page of its own, also from a snapshot that its help does not know") {
  RunFolderFake help;
  help.add("rooms/two.html", DESCRIBED);
  help.add("shared/history.html", "<summary>History</summary>");
  const Room room = RoomJSON::read("two.json", TWO);
  for (const char* snapshot : { "", "mine.snapshot" }) {
    const std::string html = HelpPage(&help, snapshot).of(room, "rooms/two.json");
    CHECK(contains(html, "Press Start."));
    CHECK_FALSE(contains(html, "A game."));
  }
}

TEST_CASE("HelpPage describes a room without a help text with the description of its JSON alone") {
  CHECK(contains(descriptionOf("other.json", R"json({"name": "Other", "description": "Two Altos", "machines": [{"label": "101", "drive0": null}]})json"), "<p>Two Altos</p>"));
}

TEST_CASE("HelpPage ends the description with whose the image of the background is and, folded, where the packs and the PROMs come from, each with its site") {
  const std::string html = descriptionOf("game.json", R"json({"name": "Game", "backgroundImage": "backgrounds/parc.jpg", "backgroundCredit": "PARC & co, 2006", "machines": [{"label": "101", "drive0": "contralto2/Disks/games.dsk"}]})json");
  CHECK(contains(html, "<p>PARC &amp; co, 2006</p><details><summary>Packs and PROMs</summary><ul class=\"origins\"><li><div class=\"name\">games.dsk</div><a class=\"site\" href=\"https://"));
  CHECK(contains(html, ">ContrAlto 2</a><div class=\"account\">The disk image, as it is there.</div></li>"));
}

TEST_CASE("HelpPage describes a room with no pack, no image and ROMs of its own with no origins") {
  CHECK_FALSE(contains(descriptionOf("sieve.json", R"json({"roms": "roms/sieve", "drive0": null})json"), "Packs and PROMs"));
}

static std::string usingInterim() {
  RunFolderFake help;
  help.add("using-interim.html", "<div data-include=\"keyboard\"></div><p class=\"onlyIOS\">Swipe</p>");
  help.add("shared/keyboard.html", "<svg/>");
  return HelpPage(&help).usingInterim();
}

TEST_CASE("HelpPage using Interim is the general help with its shared sections, a whole page as that of a room") {
  const std::string html = usingInterim();
  CHECK(html.find("<!DOCTYPE html>") == 0);
  CHECK(contains(html, "class=\"helpPanelPart helpText\""));
  CHECK(contains(html, "<div><svg/></div><p class=\"onlyIOS\">Swipe</p>"));
}

TEST_CASE("HelpPage says it is of the iOS app, so the style sheet hides what is only for the web") {
  CHECK(contains(usingInterim(), "<html class=\"ios\">"));
  CHECK(contains(helpOf("two.json"), "<html class=\"ios\">"));
}

TEST_CASE("HelpPage asks the host, as the message open, for the demo of a link instead of going to the web's page") {
  CHECK(contains(usingInterim(), "event.preventDefault();"));
  CHECK(contains(usingInterim(), "window.webkit.messageHandlers.open.postMessage(new URLSearchParams(link.search).get(\"room\"))"));
}

static std::string about() {
  RunFolderFake help;
  help.add("about.html", "<h1>A museum</h1><img src=\"screenshots/bravo.png\"/>");
  return HelpPage(&help).about();
}

TEST_CASE("HelpPage about is the text that tells what the Alto was, a whole page in the look of the Encyclopedia") {
  CHECK(about().find("<!DOCTYPE html>") == 0);
  CHECK(contains(about(), "<link rel=\"stylesheet\" href=\"encyclopedia.css\">"));
  CHECK(contains(about(), "<main class=\"encyclopedia\">\n<h1>A museum</h1><img src=\"screenshots/bravo.png\"/>"));
}

TEST_CASE("HelpPage asks the host, as the message browse, for the site of a link outside the app instead of leaving the page") {
  CHECK(contains(helpOf("two.json"), "event.target.closest(\"a[href^='https:']\")"));
  CHECK(contains(helpOf("two.json"), "window.webkit.messageHandlers.browse.postMessage(site.href)"));
}

static std::string aboutInterim() {
  RunFolderFake help;
  help.add("about-interim.html", "<h2>Interim</h2><p data-include=\"version\"></p><a class=\"door\" href=\"#credits\">Credits</a>");
  help.add("shared/version.html", "Version 1.0");
  return HelpPage(&help).aboutInterim();
}

TEST_CASE("HelpPage about Interim says what Interim is and its version, a whole page as the general help") {
  CHECK(aboutInterim().find("<!DOCTYPE html>") == 0);
  CHECK(contains(aboutInterim(), "<h2>Interim</h2><p>Version 1.0</p>"));
}

TEST_CASE("HelpPage asks the host, as the message enter, for what a door of the text about Interim leads to") {
  CHECK(contains(aboutInterim(), "window.webkit.messageHandlers.enter.postMessage(door.getAttribute(\"href\"))"));
}

static RunFolderFake encyclopedia() {
  RunFolderFake help;
  help.add("encyclopedia.html", "<h1>Encyclopedia</h1><a class=\"entry\" href=\"encyclopedia.html?entry=pygmalion\">Pygmalion</a>");
  help.add("encyclopedia/pygmalion.html", "<h1>Pygmalion</h1><img src=\"encyclopedia/pictures/720.png\"/>");
  return help;
}

TEST_CASE("HelpPage of the Encyclopedia is the list of its entries, a whole page in the look of the web's") {
  const RunFolderFake help = encyclopedia();
  const std::string   html = HelpPage(&help).encyclopedia();
  CHECK(html.find("<!DOCTYPE html>") == 0);
  CHECK(contains(html, "<link rel=\"stylesheet\" href=\"encyclopedia.css\">"));
  CHECK_FALSE(contains(html, "helpPanelPart"));
  CHECK(contains(html, "<main class=\"encyclopedia\">\n<h1>Encyclopedia</h1>"));
}

TEST_CASE("HelpPage of an entry of the Encyclopedia tells its story in the same look, and that of an entry nobody wrote is the list") {
  const RunFolderFake help = encyclopedia();
  CHECK(contains(HelpPage(&help).entry("pygmalion"), "<main class=\"encyclopedia\">\n<h1>Pygmalion</h1><img src=\"encyclopedia/pictures/720.png\"/>"));
  CHECK(HelpPage(&help).entry("calculator") == HelpPage(&help).encyclopedia());
}

TEST_CASE("HelpPage asks the host, as the message read, for the entry of a link to the Encyclopedia, with no name for the list") {
  const std::string read = "window.webkit.messageHandlers.read.postMessage(new URLSearchParams(entry.search).get(\"entry\") || \"\")";
  CHECK(contains(helpOf("two.json"), "event.target.closest(\"a.entry\")"));
  CHECK(contains(helpOf("two.json"), read));
}

TEST_CASE("HelpPage makes its buttons look pressed as the web does, in the help and in the Encyclopedia") {
  const RunFolderFake help   = encyclopedia();
  const std::string   script = "<script src=\"pressed-buttons.js\"></script>";
  CHECK(contains(helpOf("two.json"), script));
  CHECK(contains(HelpPage(&help).entry("pygmalion"), script));
}

static const std::string STARTED = "<ol>\n  <li data-skipped=\"ready\" data-machine=\"0\" data-turn=\"Start it.\">\n    <code class=\"type\">Install</code>\n  </li>\n  <li data-machine=\"0\" data-turn=\"Write.\">\n    <code class=\"type\">Laurel</code>\n  </li>\n</ol>";
static const std::string INSTALL = R"json({"name": "Mail", "machines": [{"label": "101", "drive0": null, "commands": [{"label": "Install", "text": "Install"}, {"label": "Mail", "text": "Laurel"}]}, {"label": "102", "drive0": null}]})json";

TEST_CASE("HelpPage from a snapshot has the turns, the steps and the commands left in it") {
  RunFolderFake help;
  help.add("rooms/mail.html", STARTED);
  const Room     room = RoomJSON::read("mail.json", INSTALL);
  const HelpPage page(&help, "snapshots/ready.snapshot");
  CHECK(page.turnsOf(room, "rooms/mail.json").size() == 1);
  CHECK(contains(page.stepsOf(room, "rooms/mail.json", 0), "data-typed=\"Laurel&#13;\""));
  CHECK_FALSE(contains(page.of(room, "rooms/mail.json"), "data-typed=\"Install"));
  CHECK_FALSE(contains(page.moreCommandsOf(room, "rooms/mail.json", 0), "<button"));
  CHECK(HelpPage(&help).turnsOf(room, "rooms/mail.json").size() == 2);
}
