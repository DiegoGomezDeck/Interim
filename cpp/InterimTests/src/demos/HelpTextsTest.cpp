#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomMachine.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "RunCommand.hpp"
#include "credits/Origins.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "help/HelpText.hpp"
#include "help/StepsLeft.hpp"
#include "help/TextScanner.hpp"
#include "room/HelpPlace.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>


static const std::filesystem::path RESOURCES = std::filesystem::path(CommittedRuns::roomFolder()).parent_path();
static const std::filesystem::path HELP      = RESOURCES / "help";

static RunFolderFiles folder(const std::filesystem::path& path) {
  return RunFolderFiles(path.string());
}

static std::set<std::string> stemsIn(const std::filesystem::path& path) {
  std::set<std::string> stems;
  for (const std::string& file : folder(path).fileNames()) {
    stems.insert(std::filesystem::path(file).stem().string());
  }
  return stems;
}

static std::vector<std::string> allHelpTexts() {
  std::vector<std::string> texts = { folder(HELP).text("using-interim.html"), folder(HELP).text("about.html"), folder(HELP).text("about-interim.html"), folder(HELP).text("encyclopedia.html") };
  for (const char* kind : { "rooms", "runs", "shared", "encyclopedia" }) {
    for (const std::string& file : folder(HELP / kind).fileNames()) {
      texts.push_back(folder(HELP / kind).text(file));
    }
  }
  return texts;
}

static std::vector<std::string> tagsOf(const std::string& text) {
  std::vector<std::string> tags;
  TextScanner              scanner(text);
  scanner.through("<");
  while (!scanner.atEnd()) {
    tags.push_back(scanner.through(">"));
    scanner.through("<");
  }
  return tags;
}

static std::string nameOf(const std::string& tag) {
  return tag.substr(0, tag.find(' '));
}

static bool closesEveryTagInOrder(const std::string& text) {
  std::vector<std::string> open;
  for (const std::string& tag : tagsOf(text)) {
    if (tag.front() == '/') {
      if (open.empty() || "/" + open.back() != tag) {
        return false;
      }
      open.pop_back();
    }
    else if (tag.back() != '/') {
      open.push_back(nameOf(tag));
    }
  }
  return open.empty();
}

static size_t lastMachineOf(const std::string& text) {
  size_t last = 0;
  for (const std::string& tag : tagsOf(StepsLeft(text, "").fragment())) {
    TextScanner scanner(tag);
    if (scanner.skip("li data-machine=\"")) {
      last = std::max(last, (size_t) std::stoul(scanner.upTo("\"")));
    }
  }
  return last;
}

static void addOnce(std::vector<std::string>* texts, const std::string& text) {
  if (std::find(texts->begin(), texts->end(), text) == texts->end()) {
    texts->push_back(text);
  }
}

static std::string withAngleBrackets(const std::string& html) {
  return std::regex_replace(std::regex_replace(html, std::regex("&lt;"), "<"), std::regex("&gt;"), ">");
}

static std::map<size_t, std::vector<std::string>> commandsByMachine(const std::string& text) {
  std::map<size_t, std::vector<std::string>> commands;
  size_t                                     machine = 0;
  TextScanner                                scanner(StepsLeft(text, "").fragment());
  scanner.through("<");
  while (!scanner.atEnd()) {
    if (scanner.skip("li data-machine=\"")) {
      machine = (size_t) std::stoul(scanner.upTo("\""));
    }
    if (scanner.skip("code class=\"type\">")) {
      addOnce(&commands[machine], withAngleBrackets(scanner.upTo("<")));
    }
    scanner.through("<");
  }
  return commands;
}

TEST_CASE("Every web room and every web run has its help text, and there is none of another") {
  CHECK(stemsIn(HELP / "rooms") == stemsIn(RESOURCES / "rooms"));
  CHECK(stemsIn(HELP / "runs") == stemsIn(RESOURCES / "runs"));
}

TEST_CASE("Every help text closes each tag it opens, in order, so it can go inside a page") {
  for (const std::string& text : allHelpTexts()) {
    INFO(text);
    CHECK(closesEveryTagInOrder(text));
  }
}

TEST_CASE("Every shared section a help text includes is there, and every one that is there is included") {
  std::set<std::string> included;
  for (const std::string& text : allHelpTexts()) {
    for (const std::string& section : HelpText(text).sections()) {
      included.insert(section);
    }
  }
  CHECK(included == stemsIn(HELP / "shared"));
}

static bool includes(const std::string& text, const std::string& section) {
  const std::vector<std::string> sections = HelpText(text).sections();
  return std::find(sections.begin(), sections.end(), section) != sections.end();
}

static bool usesPack(const std::filesystem::path& file, const std::string& pack) {
  return folder(file.parent_path()).text(file.filename().string()).find(pack) != std::string::npos;
}

static bool needsRestrictedFiles(const std::filesystem::path& file) {
  return !usesPack(file, "\"roms\": \"roms/");
}

TEST_CASE("Every help text says how to get the disks it needs, which are not in git, but for a demo with ROMs of its own and no pack, and the one that uses the pack of Ivy, that of Indigo, that of TeX, that of Mockingbird, that of Straw, that of Beads, that of SHAZAM, that of Poplar, that of BOUNCE, that of WOPR or that of TeleSil how to build it") {
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      const std::string text = folder(HELP / kind).text(stem + ".html");
      CHECK(includes(text, "disks") == needsRestrictedFiles(RESOURCES / kind / (stem + ".json")));
      CHECK(includes(text, "ivy-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "ivy.dsk300"));
      CHECK(includes(text, "indigo-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "indigo.dsk300"));
      CHECK(includes(text, "tex-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/tex.dsk44"));
      CHECK(includes(text, "mockingbird-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/mockingbird.dsk44"));
      CHECK(includes(text, "straw-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/straw.dsk44"));
      CHECK(includes(text, "beads-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/beads.dsk44"));
      CHECK(includes(text, "shazam-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/shazam.dsk"));
      CHECK(includes(text, "poplar-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/poplar.dsk44"));
      CHECK(includes(text, "bounce-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/bounce.dsk"));
      CHECK(includes(text, "wopr-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/wopr.dsk"));
      CHECK(includes(text, "telesil-pack") == usesPack(RESOURCES / kind / (stem + ".json"), "disks/diablo/telesil.dsk44"));
    }
  }
}

TEST_CASE("Every step of a room's help is on an Alto of the room, and a run's help is on its only Alto") {
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    INFO(stem);
    CHECK(lastMachineOf(folder(HELP / "rooms").text(stem + ".html")) < (size_t) WebRooms::room(stem + ".json").size());
  }
  for (const std::string& stem : stemsIn(HELP / "runs")) {
    INFO(stem);
    CHECK(lastMachineOf(folder(HELP / "runs").text(stem + ".html")) == 0);
  }
}

TEST_CASE("The help of the keyboard demo shows the drawing of the Alto's keyboard") {
  CHECK(includes(folder(HELP / "runs").text("keytest.html"), "keyboard"));
}

TEST_CASE("The general help has the drawing of the Alto's keyboard and suggests the keyboard demo") {
  const std::string text = folder(HELP).text("using-interim.html");
  CHECK(includes(text, "keyboard"));
  CHECK(text.find("href=\"room.html?room=runs/keytest.json\"") != std::string::npos);
}

static const std::filesystem::path WEB_PAGES = RESOURCES / ".." / "Emscripten" / "InterimAppEmscripten" / "html";
static const std::filesystem::path IOS_APP   = RESOURCES / ".." / "iOS" / "Interim";
static const std::filesystem::path LOBBY     = RESOURCES / ".." / "cpp" / "InterimHost" / "room";

static std::string textOfFile(const std::filesystem::path& path) {
  std::ostringstream text;
  text << std::ifstream(path).rdbuf();
  return text.str();
}

static std::string textOfEveryFileIn(const std::filesystem::path& path) {
  std::string text;
  for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(path)) {
    if (entry.is_regular_file()) {
      text += textOfFile(entry.path());
    }
  }
  return text;
}

static std::vector<std::string> matchesOf(const std::string& pattern, const std::string& text) {
  const std::regex         expression(pattern);
  std::vector<std::string> matches;
  for (std::sregex_iterator match(text.begin(), text.end(), expression); match != std::sregex_iterator(); ++match) {
    matches.push_back((*match)[1]);
  }
  return matches;
}

static std::string withoutTags(const std::string& html) {
  TextScanner scanner(html);
  std::string text = scanner.upTo("<");
  while (!scanner.atEnd()) {
    scanner.through(">");
    text += scanner.upTo("<");
  }
  return std::regex_replace(text, std::regex("^\\s+|\\s+$"), "");
}

static std::vector<std::string> buttonsOf(const std::string& page) {
  const std::string        html = textOfFile(WEB_PAGES / page);
  std::vector<std::string> buttons;
  TextScanner              scanner(html.substr(0, html.find("<dialog")));
  scanner.through("<button type=\"button\"");
  while (!scanner.atEnd()) {
    scanner.through(">");
    buttons.push_back(withoutTags(scanner.through("</button>")));
    scanner.through("<button type=\"button\"");
  }
  return buttons;
}

static bool isOnlyAnIcon(const std::string& button) {
  return button.empty() || button == "×";
}

TEST_CASE("The general help names every button that the room of the web has, so that a new one is told") {
  const std::string              text    = folder(HELP).text("using-interim.html");
  const std::vector<std::string> buttons = buttonsOf("room.html");
  CHECK_FALSE(buttons.empty());
  for (const std::string& button : buttons) {
    INFO(button);
    CHECK((isOnlyAnIcon(button) || text.find(">" + button + "</b>") != std::string::npos));
  }
}

TEST_CASE("The general help is parts that fold, with only the first one, the keyboard, open") {
  const std::string text = folder(HELP).text("using-interim.html");
  CHECK(text.rfind("<details data-section=\"keyboard\" open>\n  <summary>Keyboard</summary>", 0) == 0);
  CHECK(matchesOf("(<details[^>]* open>)", text).size() == 1);
  CHECK(matchesOf("(<details)", text).size() == matchesOf("(<summary>)", text).size());
}

static std::vector<HelpPlace> everyHelpPlace() {
  const PageRect         rect(0, 0, 490, 600);
  std::vector<HelpPlace> places = { HelpPlace::keyboardIn(rect), HelpPlace::mouseIn(rect), HelpPlace::ethernetAt(rect) };
  for (DeviceKind kind : { DeviceKind::AUDIO_DAC, DeviceKind::LOUDSPEAKER, DeviceKind::DOVER, DeviceKind::HYTYPE, DeviceKind::FIRST_DIABLO, DeviceKind::SECOND_DIABLO, DeviceKind::TRIDENT_T80, DeviceKind::TRIDENT_T300 }) {
    places.push_back(HelpPlace::deviceAt(AltoDevice(kind, "device"), 0, rect));
  }
  return places;
}

TEST_CASE("The general help has the part that each drawn thing opens, in the web and in the iOS app") {
  const std::string text = folder(HELP).text("using-interim.html");
  for (const HelpPlace& place : everyHelpPlace()) {
    const std::string section = " data-section=\"" + place.section() + "\"";
    for (const std::string& host : { "onlyWeb", "onlyIOS" }) {
      INFO(place.section() << " " << host);
      CHECK((text.find("<details" + section) != std::string::npos || text.find("<details class=\"" + host + "\"" + section) != std::string::npos));
    }
  }
}

TEST_CASE("What the general help names in bold is in the web page or in the iOS app, so that a control with another name is told") {
  const std::string              hosts = textOfEveryFileIn(WEB_PAGES) + textOfEveryFileIn(IOS_APP) + textOfEveryFileIn(LOBBY);
  const std::vector<std::string> named = matchesOf("<b[^>]*>([^<]+)</b>", folder(HELP).text("using-interim.html"));
  CHECK_FALSE(named.empty());
  for (const std::string& name : named) {
    INFO(name);
    CHECK(hosts.find(name) != std::string::npos);
  }
}

static bool hasARunLabelled(const std::string& labelStart) {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&runs);
  for (int index = 0; index < catalogue.size(); index++) {
    if (catalogue.room(index).cardLabel().rfind(labelStart, 0) == 0) {
      return true;
    }
  }
  return false;
}

TEST_CASE("The text of the lobby does not say that every program is as it was kept, while a run is labelled a backport") {
  REQUIRE(hasARunLabelled("Backport"));
  CHECK(folder(HELP).text("about.html").find("<b>Backport</b>") != std::string::npos);
}

TEST_CASE("The text of the lobby says that some programs are of our time, while a run is labelled modern") {
  REQUIRE(hasARunLabelled("Modern"));
  CHECK(folder(HELP).text("about.html").find("<b>Modern</b>") != std::string::npos);
}

TEST_CASE("The text about Interim has its icon, its version and the doors to the museum, the general help and the credits, which both apps open") {
  const std::string text = folder(HELP).text("about-interim.html");
  CHECK(text.find("<img src=\"icons/icon-192.png\"") != std::string::npos);
  CHECK(includes(text, "version"));
  std::vector<std::string> doors;
  for (const std::string& tag : tagsOf(text)) {
    if (tag.rfind("a class=\"door\"", 0) == 0) {
      doors.push_back(tag);
    }
  }
  CHECK(text.find("<a class=\"door\" href=\"#lobbyHelp\">Using Interim</a>") != std::string::npos);
  CHECK(doors == std::vector<std::string>({ "a class=\"door\" href=\"museum.html\"", "a class=\"door\" href=\"#lobbyHelp\"", "a class=\"door\" href=\"#credits\"" }));
}

static const std::string DEMO = "a class=\"demo\" href=\"room.html?room=runs/";

static bool opensADemoThatIsThere(const std::string& tag) {
  const std::set<std::string> runs = stemsIn(HELP.parent_path() / "runs");
  const std::string           run  = tag.substr(DEMO.size(), tag.find(".json\"") - DEMO.size());
  return runs.count(run) == 1;
}

TEST_CASE("Every demo a help text opens is a run that is there, which the web and the iOS app open") {
  for (const std::string& text : allHelpTexts()) {
    for (const std::string& tag : tagsOf(text)) {
      INFO(tag);
      CHECK((tag.rfind("a class=\"demo\"", 0) != 0 || (tag.rfind(DEMO, 0) == 0 && opensADemoThatIsThere(tag))));
    }
  }
}

static const std::string ENCYCLOPEDIA = "a class=\"entry\" href=\"encyclopedia.html\"";
static const std::string ENTRY        = "a class=\"entry\" href=\"encyclopedia.html?entry=";
static const std::string PICTURE      = "img src=\"encyclopedia/pictures/";
static const std::string SCREENSHOT   = "img src=\"screenshots/";

static std::string attributeOf(const std::string& tag, const std::string& start) {
  return tag.substr(start.size(), tag.find('"', start.size()) - start.size());
}

static std::vector<std::string> startedBy(const std::string& start, const std::string& text) {
  std::vector<std::string> attributes;
  for (const std::string& tag : tagsOf(text)) {
    if (tag.rfind(start, 0) == 0) {
      addOnce(&attributes, attributeOf(tag, start));
    }
  }
  return attributes;
}

static std::set<std::string> asSet(const std::vector<std::string>& texts) {
  return std::set<std::string>(texts.begin(), texts.end());
}

TEST_CASE("The Encyclopedia leads to every entry that is written, and to no other") {
  CHECK_FALSE(stemsIn(HELP / "encyclopedia").empty());
  CHECK(asSet(startedBy(ENTRY, folder(HELP).text("encyclopedia.html"))) == stemsIn(HELP / "encyclopedia"));
}

static std::vector<std::string> insidesOf(const std::string& start, const std::string& end, const std::string& text) {
  std::vector<std::string> insides;
  for (size_t from = text.find(start); from != std::string::npos; from = text.find(start, from + 1)) {
    const size_t inside = from + start.size();
    insides.push_back(text.substr(inside, text.find(end, inside) - inside));
  }
  return insides;
}

static std::vector<std::string> entriesUnder(const std::string& title, const std::string& list) {
  const size_t start = list.find("<h2 class=\"kind\">" + title + "</h2>");
  return startedBy(ENTRY, list.substr(start, list.find("<h2 class=\"kind\">", start + 1) - start));
}

TEST_CASE("The list of the Encyclopedia tells the programs, the hardware and the people apart, each under its title") {
  const std::string list = folder(HELP).text("encyclopedia.html");
  CHECK(insidesOf("<h2 class=\"kind\">", "</h2>", list) == std::vector<std::string>{ "Programs", "Hardware", "People" });
  CHECK(entriesUnder("Hardware", list) == std::vector<std::string>{ "mouse", "keyboard", "dover", "hytype", "ethernet", "disks", "sound" });
  CHECK(entriesUnder("People", list) == std::vector<std::string>{ "people", "kay", "thacker", "lampson", "tesler", "ingalls", "goldberg", "warnock" });
}

TEST_CASE("The general help leads to the entry of each piece of hardware that has one, in the web and in the iOS app, in another tab, as the room keeps running") {
  const std::string                                      text     = folder(HELP).text("using-interim.html");
  const std::vector<std::pair<std::string, std::string>> sections = { { "mouse", "mouse" }, { "keyboard", "keyboard" }, { "printers", "dover" }, { "printers", "hytype" }, { "sound", "sound" }, { "ethernet", "ethernet" }, { "disks", "disks" } };
  for (const std::pair<std::string, std::string>& entryOfSection : sections) {
    const std::string& section = entryOfSection.first;
    const std::string& entry   = entryOfSection.second;
    for (const std::string& host : { "onlyWeb", "onlyIOS" }) {
      INFO(section, " ", host);
      const std::string own  = "<details class=\"" + host + "\" data-section=\"" + section + "\"";
      const std::string both = "<details data-section=\"" + section + "\"";
      const size_t      from = std::min(text.find(own), text.find(both));
      REQUIRE(from != std::string::npos);
      CHECK(text.substr(from, text.find("</details>", from) - from).find("<" + ENTRY + entry + "\" target=\"_blank\"") != std::string::npos);
    }
  }
}

TEST_CASE("The page of the people has each one once, with a name of its own to link to, and what they did, and leads to where it is told or can be tried") {
  const std::string              page   = folder(HELP / "encyclopedia").text("people.html");
  const std::vector<std::string> people = insidesOf("<li id=\"", "</li>", page);
  std::set<std::string>          names;
  CHECK_FALSE(people.empty());
  for (const std::string& person : people) {
    INFO(person);
    names.insert(person.substr(0, person.find('"')));
    CHECK(insidesOf("<h3>", "</h3>", person).size() == 1);
    CHECK(insidesOf("<p>", "</p>", person).size() == 1);
    CHECK(person.find("<a ") != std::string::npos);
  }
  CHECK(names.size() == people.size());
}

TEST_CASE("The page of the people leads to that of each person who has one") {
  const std::string           list   = folder(HELP).text("encyclopedia.html");
  const std::set<std::string> linked = asSet(startedBy(ENTRY, folder(HELP / "encyclopedia").text("people.html")));
  for (const std::string& person : startedBy(ENTRY, list.substr(list.find("<h2 class=\"kind\">People</h2>")))) {
    INFO(person);
    CHECK((person == "people" || linked.count(person) == 1));
  }
}

TEST_CASE("The parts that the page of the people offers at its top are all its sections, in their order") {
  const std::string page = folder(HELP / "encyclopedia").text("people.html");
  CHECK(insidesOf("<a href=\"#", "\"", page) == insidesOf("<section id=\"", "\"", page));
}

TEST_CASE("Every entry has the demo of what it tells") {
  for (const std::string& stem : stemsIn(HELP / "encyclopedia")) {
    INFO(stem);
    CHECK_FALSE(startedBy(DEMO, folder(HELP / "encyclopedia").text(stem + ".html")).empty());
  }
}

TEST_CASE("Every picture the Encyclopedia shows is there and says what it shows, and every one that is there is shown") {
  std::set<std::string> shown;
  for (const std::string& text : allHelpTexts()) {
    for (const std::string& tag : tagsOf(text)) {
      if (tag.rfind(PICTURE, 0) == 0) {
        INFO(tag);
        shown.insert(attributeOf(tag, PICTURE));
        CHECK(std::regex_search(tag, std::regex(" width=\"[0-9]+\" height=\"[0-9]+\" alt=\"[^\"]+\"")));
      }
    }
  }
  const std::vector<std::string> pictures = folder(HELP / "encyclopedia" / "pictures").fileNames();
  CHECK(shown == asSet(pictures));
}

TEST_CASE("Every screenshot of a demo that an entry shows is there, and says its size and what it shows") {
  const std::set<std::string> screenshots = asSet(folder(HELP.parent_path() / "screenshots").fileNames());
  int                         pictures    = 0;
  for (const std::string& stem : stemsIn(HELP / "encyclopedia")) {
    for (const std::string& tag : tagsOf(folder(HELP / "encyclopedia").text(stem + ".html"))) {
      if (tag.rfind(SCREENSHOT, 0) == 0) {
        INFO(tag);
        pictures++;
        CHECK(screenshots.count(attributeOf(tag, SCREENSHOT)) == 1);
        CHECK(std::regex_search(tag, std::regex(" width=\"[0-9]+\" height=\"[0-9]+\" alt=\"[^\"]+\"")));
      }
    }
  }
  CHECK(pictures > 0);
}

TEST_CASE("Every link of a help text to the Encyclopedia leads to it or to an entry that is written, and that of a room or a run in another tab, as the room keeps running") {
  for (const std::string& text : allHelpTexts()) {
    for (const std::string& tag : tagsOf(text)) {
      INFO(tag);
      CHECK((tag.rfind("a class=\"entry\"", 0) != 0 || tag == ENCYCLOPEDIA || (tag.rfind(ENTRY, 0) == 0 && stemsIn(HELP / "encyclopedia").count(attributeOf(tag, ENTRY)) == 1)));
    }
  }
  for (const char* kind : { "rooms", "runs", "shared" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      for (const std::string& tag : tagsOf(folder(HELP / kind).text(stem + ".html"))) {
        INFO(tag);
        CHECK((tag.rfind("a class=\"entry\"", 0) != 0 || tag.find("\" target=\"_blank\"") != std::string::npos));
      }
    }
  }
}

TEST_CASE("The text of the lobby on the Alto leads to the Encyclopedia") {
  CHECK(folder(HELP).text("about.html").find("<" + ENCYCLOPEDIA + ">") != std::string::npos);
}

TEST_CASE("The text of the lobby on the Alto leads to the people who made it") {
  CHECK(startedBy(ENTRY, folder(HELP).text("about.html")) == std::vector<std::string>{ "people" });
}

static std::string helpOf(const Run& run) {
  return folder(HELP / "runs").text(std::filesystem::path(run.file()).stem().string() + ".html");
}

static void checkThatItsHelpLeadsToItsEntry(const Room& room, const std::string& help) {
  INFO(room.name());
  const std::vector<std::string> entries = startedBy(ENTRY, help);
  CHECK(entries == (room.entry().empty() ? std::vector<std::string>() : std::vector<std::string>{ room.entry() }));
}

TEST_CASE("The help of a run or of a room leads to the entry of the Encyclopedia that its card leads to, and none when it has none") {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&runs);
  for (int index = 0; index < catalogue.size(); index++) {
    checkThatItsHelpLeadsToItsEntry(catalogue.room(index), helpOf(catalogue.run(index)));
  }
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    checkThatItsHelpLeadsToItsEntry(WebRooms::room(stem + ".json"), folder(HELP / "rooms").text(stem + ".html"));
  }
}

static bool listsCommandsOutsideTheSteps(const std::string& text) {
  int stepLists  = 0;
  int unnumbered = 0;
  for (const std::string& tag : tagsOf(text)) {
    stepLists  += (tag == "ol") - (tag == "/ol");
    unnumbered += (tag == "ul") - (tag == "/ul");
    if (tag == "code class=\"type\"" && unnumbered > 0 && stepLists == 0) {
      return true;
    }
  }
  return false;
}

TEST_CASE("No help text lists commands to type outside its steps, as More commands, at its end, has the list") {
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      CHECK_FALSE(listsCommandsOutsideTheSteps(folder(HELP / kind).text(stem + ".html")));
    }
  }
}

static bool tellsHistory(const std::string& text) {
  const std::vector<std::string> sections = HelpText(text).sections();
  return std::any_of(sections.begin(), sections.end(), [](const std::string& section) { return section.rfind("history-", 0) == 0; });
}

TEST_CASE("Every help text of a room and of a run starts with its description, and all that says what the demo is, its history, its entry of the Encyclopedia and the recipe of its disks, is there and not in the help") {
  const std::regex whatItIs("data-include=\"history-|class=\"entry\"|(made|repaired)</a>: our recipe|<h3>What it is</h3>");
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      const HelpText text(folder(HELP / kind).text(stem + ".html"));
      CHECK(text.description().html({}).find("data-include=\"history-") != std::string::npos);
      CHECK_FALSE(std::regex_search(text.withoutDescription().html({}), whatItIs));
    }
  }
}

TEST_CASE("The help of a room goes straight to the sections that its steps need and to its steps, as what the room shows is in its description") {
  const std::regex sectionsAndSteps("^(<details data-include=\"[^\"]+\"></details>\n)*<ol>");
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    INFO(stem);
    CHECK(std::regex_search(HelpText(folder(HELP / "rooms").text(stem + ".html")).withoutDescription().html({}), sectionsAndSteps));
  }
}

TEST_CASE("Every help text of a room and of a run tells the history of what it shows") {
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      CHECK(tellsHistory(folder(HELP / kind).text(stem + ".html")));
    }
  }
}

static const std::string YEARS = "<ul class=\"years\">\n";

static bool tellsYears(const std::string& text) {
  const std::vector<std::string> sections = HelpText(text).sections();
  return std::any_of(sections.begin(), sections.end(), [](const std::string& section) { return folder(HELP / "shared").text(section + ".html").find(YEARS) != std::string::npos; });
}

TEST_CASE("Every help text of a room and of a run tells in which year its programs were made") {
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      CHECK(tellsYears(folder(HELP / kind).text(stem + ".html")));
    }
  }
}

static std::vector<std::string> yearsOf(const std::string& text) {
  const std::size_t        start = text.find(YEARS) + YEARS.size();
  std::istringstream       lines(text.substr(start, text.find("</ul>", start) - start));
  std::vector<std::string> years;
  for (std::string line; std::getline(lines, line);) {
    years.push_back(line);
  }
  return years;
}

static bool saysWhatItRestsOn(const std::string& years) {
  const std::vector<std::string> sources = { "  <li>Written in the program: ", "  <li>Date of the file, and the program can be older: ", "  <li>Date of its manual: " };
  return std::any_of(sources.begin(), sources.end(), [&years](const std::string& source) { return years.rfind(source, 0) == 0; });
}

TEST_CASE("The years of the programs say what they rest on: the program itself, the date of its file or its manual") {
  for (const std::string& stem : stemsIn(HELP / "shared")) {
    const std::string text = folder(HELP / "shared").text(stem + ".html");
    if (text.find(YEARS) != std::string::npos) {
      INFO(stem);
      for (const std::string& years : yearsOf(text)) {
        INFO(years);
        CHECK(saysWhatItRestsOn(years));
      }
    }
  }
}

static bool isSite(const std::string& tag) {
  return nameOf(tag) == "a" && tag.find("href=\"http") != std::string::npos;
}

static bool opensASecureSiteOutsideTheRoom(const std::string& tag) {
  return tag.rfind("a href=\"https://", 0) == 0 && tag.find("\" target=\"_blank\" rel=\"noopener\"") != std::string::npos;
}

TEST_CASE("Every site a help text links to is https and opens outside the room, which keeps running") {
  for (const std::string& text : allHelpTexts()) {
    for (const std::string& tag : tagsOf(text)) {
      INFO(tag);
      CHECK((!isSite(tag) || opensASecureSiteOutsideTheRoom(tag)));
    }
  }
}

TEST_CASE("Every history links to where it comes from, and so does the text of the lobby on the Alto") {
  std::vector<std::string> texts = { folder(HELP).text("about.html") };
  for (const std::string& stem : stemsIn(HELP / "shared")) {
    if (stem.rfind("history-", 0) == 0) {
      texts.push_back(folder(HELP / "shared").text(stem + ".html"));
    }
  }
  CHECK(texts.size() > 1);
  for (const std::string& text : texts) {
    const std::vector<std::string> tags = tagsOf(text);
    INFO(text);
    CHECK(std::any_of(tags.begin(), tags.end(), isSite));
  }
}

static const std::string RECIPES = "https://github.com/DiegoGomezDeck/Interim/tree/main/recoveries/alto/";

static const std::map<std::string, std::string> RECIPE_OF_PACK = {
  { "ProofReader.dsk", "proofreader" },
  { "BravoX-BFS.dsk", "bravox" },
  { "Mesa5-DP0.dsk44", "mesa-5" },
  { "ale.dsk", "ale" },
  { "alto-boots.dsk44", "boot-files" },
  { "beads.dsk44", "beads" },
  { "blackjack.dsk", "blackjack" },
  { "bounce.dsk", "bounce" },
  { "cholla.dsk", "cholla" },
  { "crumple.dsk", "crumple" },
  { "dds.dsk", "dds" },
  { "fred.dsk", "fred" },
  { "griffin.dsk", "griffin" },
  { "gypsy.dsk", "gypsy" },
  { "jam.dsk", "jam" },
  { "laurel-jam.dsk", "laurel-jam" },
  { "laurel-programs.dsk", "laurel-basic" },
  { "ledger.dsk", "ledger" },
  { "menuedit.dsk", "menuedit" },
  { "mesa6.dsk44", "mesa-6" },
  { "messenger.dsk", "messenger" },
  { "mockingbird.dsk44", "mockingbird" },
  { "netboot-games.dsk44", "netboot-games" },
  { "optical-mouse.dsk", "optical-mouse" },
  { "poplar.dsk44", "poplar" },
  { "poppy.dsk", "poppy" },
  { "pygmalion.dsk", "pygmalion" },
  { "simmos.dsk", "simmos" },
  { "stancsl.dsk", "stanford-disk" },
  { "straw.dsk44", "straw" },
  { "telesil.dsk44", "telesil" },
  { "tex.dsk44", "tex" },
  { "ugh.dsk", "ugh" },
  { "viewdata.dsk", "viewdata" }
};

static std::string withItsSections(const std::string& help) {
  std::string text = help;
  for (const std::string& section : HelpText(help).sections()) {
    text += folder(HELP / "shared").text(section + ".html");
  }
  return text;
}

static void checkThatItsHelpLinksToTheRecipesOfItsPacks(const Room& room, const std::string& help) {
  const std::string shown = withItsSections(help);
  for (const Origin& origin : Origins::of(room)) {
    const auto recipe = RECIPE_OF_PACK.find(origin.name());
    if (recipe != RECIPE_OF_PACK.end()) {
      INFO(room.name() << " runs " << origin.name());
      CHECK(shown.find("\"" + RECIPES + recipe->second + "\"") != std::string::npos);
    }
  }
}

TEST_CASE("The help of a run or of a room links to the published recipe of each pack that has one") {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&runs);
  for (int index = 0; index < catalogue.size(); index++) {
    checkThatItsHelpLinksToTheRecipesOfItsPacks(catalogue.room(index), helpOf(catalogue.run(index)));
  }
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    checkThatItsHelpLinksToTheRecipesOfItsPacks(WebRooms::room(stem + ".json"), folder(HELP / "rooms").text(stem + ".html"));
  }
}

TEST_CASE("The text of the lobby on the Alto links to the published recipes") {
  CHECK(folder(HELP).text("about.html").find("\"https://github.com/DiegoGomezDeck/Interim/tree/main/recoveries\"") != std::string::npos);
}

static const std::string INVENTIONS = "<ul class=\"inventions\">";
static const std::string LEGACY     = "<ul class=\"legacy\">";

static std::vector<std::string> itemsOf(const std::string& list, const std::string& text) {
  std::vector<std::string> items;
  TextScanner              lists(text);
  for (lists.through(list); !lists.atEnd(); lists.through(list)) {
    TextScanner itemsLeft(lists.through("</ul>"));
    for (itemsLeft.through("<li>"); !itemsLeft.atEnd(); itemsLeft.through("<li>")) {
      items.push_back(itemsLeft.through("</li>"));
    }
  }
  return items;
}

static void checkThatEveryItemLinksToASite(const std::string& list, const std::string& text) {
  REQUIRE(text.find(list) != std::string::npos);
  const std::vector<std::string> items = itemsOf(list, text);
  CHECK_FALSE(items.empty());
  for (const std::string& item : items) {
    INFO(item);
    const std::vector<std::string> tags = tagsOf(item);
    CHECK(std::any_of(tags.begin(), tags.end(), isSite));
  }
}

TEST_CASE("The text of the lobby tells what was invented on the Alto, each with a link to its source, and has demos to try it") {
  const std::string text = folder(HELP).text("about.html");
  CHECK(text.find(DEMO) != std::string::npos);
  checkThatEveryItemLinksToASite(INVENTIONS, text);
  for (const std::string& item : itemsOf(INVENTIONS, text)) {
    INFO(item);
    CHECK(item.find("<h3>") != std::string::npos);
  }
}

TEST_CASE("Every picture of the text of the lobby on the Alto is a screenshot that is there, and says its size and what it shows") {
  const std::set<std::string> screenshots = asSet(folder(HELP.parent_path() / "screenshots").fileNames());
  int                         pictures    = 0;
  for (const std::string& tag : tagsOf(folder(HELP).text("about.html"))) {
    if (tag.rfind("img ", 0) == 0) {
      INFO(tag);
      pictures++;
      CHECK(tag.rfind(SCREENSHOT, 0) == 0);
      CHECK(screenshots.count(attributeOf(tag, SCREENSHOT)) == 1);
      CHECK(std::regex_search(tag, std::regex(" width=\"[0-9]+\" height=\"[0-9]+\" alt=\"[^\"]+\"")));
    }
  }
  CHECK(pictures > 0);
}

TEST_CASE("The text of the lobby tells what came of the Alto, each with a link to its source") {
  checkThatEveryItemLinksToASite(LEGACY, folder(HELP).text("about.html"));
}

static std::vector<std::string> commandsOf(const RoomMachine& machine) {
  std::vector<std::string> commands;
  for (const RunCommand& command : machine.run().commands()) {
    commands.push_back(command.text());
  }
  return commands;
}

static bool hasCommandLabelled(const Run& run, const std::string& label) {
  const std::vector<RunCommand>& commands = run.commands();
  return std::any_of(commands.begin(), commands.end(), [&label](const RunCommand& command) { return command.label() == label; });
}

TEST_CASE("The help of every run with a command that starts Draw or Neptune, or opens Bravo's own manual, says how to use it, and no other run's help does") {
  const RunFolderFiles                     runs(CommittedRuns::runFolder());
  const RunCatalogue                       catalogue(&runs);
  const std::map<std::string, std::string> sections = { { "Bravo's manual", "bravo-lesson" }, { "Draw", "draw" }, { "Neptune", "neptune" } };
  REQUIRE(catalogue.size() > 0);
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    for (const std::pair<const std::string, std::string>& section : sections) {
      INFO(run.file(), ", ", section.first);
      CHECK(includes(helpOf(run), section.second) == hasCommandLabelled(run, section.first));
    }
  }
}

TEST_CASE("The help of every run that has the menus of Bravo X starts with a letter to write, dress and save with them") {
  for (const std::string& stem : stemsIn(HELP / "runs")) {
    INFO(stem);
    const std::string text = folder(HELP / "runs").text(stem + ".html");
    CHECK(includes(text, "bravox-lesson") == includes(text, "bravox"));
  }
}

TEST_CASE("The help of the Executive says how * finds files, with no button, as its RETURN would run the first one found, and what FileStat shows") {
  const std::string text = folder(HELP / "shared").text("executive.html");
  CHECK(text.find("<code>*.run?</code>") != std::string::npos);
  CHECK(text.find("<code>FileStat file</code>") != std::string::npos);
}

TEST_CASE("The help of Gypsy says which of its two folders opens the document that takes bold, and that Ctrl+F lets a text of the other one take it") {
  const std::string help = folder(HELP / "runs").text("gypsy.html");
  CHECK(help.find("Miscellaneous programs, files, etc.") != std::string::npos);
  CHECK(help.find("<kbd>Ctrl+F</kbd>") != std::string::npos);
}

TEST_CASE("The help of Gypsy says, in the step that opens the document, the line to press in each page and the folder that is not for this") {
  const std::string help = folder(HELP / "runs").text("gypsy.html");
  const size_t      open = help.find("<h3>Open the document to write in</h3>");
  REQUIRE(open != std::string::npos);
  const std::string step = help.substr(open, help.find("</li>\n  <li>", open) - open);
  CHECK(step.find("<samp>An empty text document</samp>") != std::string::npos);
  CHECK(step.find("<samp>Fetch the Working Draft</samp>") != std::string::npos);
  CHECK(step.find("<samp>Miscellaneous programs, files, etc.</samp>") != std::string::npos);
  CHECK(step.find("<samp>Fetch {empty}</samp>") != std::string::npos);
}

TEST_CASE("The help of Gypsy says that a double click takes a whole word, and with which button of the mouse") {
  const std::string help = folder(HELP / "runs").text("gypsy.html");
  const size_t      word = help.find("<h3>Take a whole word</h3>");
  REQUIRE(word != std::string::npos);
  const std::string step = help.substr(word, help.find("</li>", word) - word);
  CHECK(step.find("Double-click") != std::string::npos);
  CHECK(step.find("<b class=\"yellow\">YELLOW</b>") != std::string::npos);
}

static const std::string STEP     = "li data-machine=\"";
static const std::string SENTENCE = "\" data-turn=\"";

struct TurnStep {
  std::string machine;
  std::string sentence;
  bool        startsATurn;
};

static std::vector<TurnStep> turnStepsOf(const std::string& text) {
  std::vector<TurnStep> steps;
  for (const std::string& tag : tagsOf(text)) {
    if (tag.rfind(STEP, 0) == 0) {
      const size_t sentence = tag.find(SENTENCE);
      steps.push_back({ attributeOf(tag, STEP), sentence == std::string::npos ? "" : attributeOf(tag, tag.substr(0, sentence) + SENTENCE), sentence != std::string::npos });
    }
  }
  return steps;
}

static void checkThatItGoesFromOneAltoToAnother(const std::vector<TurnStep>& steps) {
  for (size_t index = 1; index < steps.size(); index++) {
    INFO("step ", index + 1);
    CHECK((steps[index].machine != steps[index - 1].machine) == steps[index].startsATurn);
  }
}

static std::vector<std::string> startsOf(const Room& demo) {
  std::vector<std::string> starts = { "" };
  for (const NamedSnapshot& snapshot : demo.snapshots()) {
    starts.push_back(snapshot.file());
  }
  return starts;
}

static std::string stepsLeftIn(const std::string& stem, const std::string& start) {
  return TextScanner(StepsLeft(folder(HELP / "rooms").text(stem + ".html"), start).fragment()).upTo("<details class=\"skipped\">");
}

TEST_CASE("The help of every room goes by turns, from its first step on, each with the steps of one Alto until those of another, from scratch and from each of its snapshots") {
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    for (const std::string& start : startsOf(WebRooms::room(stem + ".json"))) {
      INFO(stem, " ", start);
      const std::vector<TurnStep> steps = turnStepsOf(stepsLeftIn(stem, start));
      CHECK((!start.empty() || !steps.empty()));
      CHECK((steps.empty() || steps.front().startsATurn));
      checkThatItGoesFromOneAltoToAnother(steps);
    }
  }
}

static bool isASentence(const std::string& text) {
  return std::regex_match(text, std::regex("[A-Z][^<>&]+[.]"));
}

TEST_CASE("Every turn of a room says in a sentence with no markup what its Alto does then") {
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    for (const std::string& start : startsOf(WebRooms::room(stem + ".json"))) {
      INFO(stem, " ", start);
      for (const TurnStep& step : turnStepsOf(stepsLeftIn(stem, start))) {
        INFO(step.sentence);
        CHECK((!step.startsATurn || isASentence(step.sentence)));
      }
    }
  }
}

static std::string outsideTheTurns(const std::string& text) {
  TextScanner scanner(text);
  std::string outside(scanner.upTo("<ol>"));
  scanner.through("\n</ol>");
  while (!scanner.atEnd()) {
    outside += scanner.next();
  }
  return outside;
}

TEST_CASE("The help of a room has steps and commands to type only in its turns, as they are to start the demo and only there a command knows its Alto") {
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    INFO(stem);
    const std::vector<std::string> tags = tagsOf(outsideTheTurns(folder(HELP / "rooms").text(stem + ".html")));
    CHECK(std::count(tags.begin(), tags.end(), "ol") == 0);
    CHECK(std::count(tags.begin(), tags.end(), "code class=\"type\"") == 0);
  }
}

TEST_CASE("Each Alto on a room's cable has as commands what the steps of the room's help type on it, in their order") {
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    const Room                                 room     = WebRooms::room(stem + ".json");
    std::map<size_t, std::vector<std::string>> commands = commandsByMachine(folder(HELP / "rooms").text(stem + ".html"));
    for (int machine = 0; machine < room.size(); machine++) {
      if (room.machine(machine).isOnTheRoomCable()) {
        INFO(stem, ", ", room.machine(machine).label());
        CHECK(commandsOf(room.machine(machine)) == commands[(size_t) machine]);
      }
    }
  }
}

TEST_CASE("The card of each Alto of a room says in its help every command it has, and on a room's cable what the Alto does in the demo, not how to write with Bravo") {
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    const Room room = WebRooms::room(stem + ".json");
    for (int machine = 0; machine < room.size(); machine++) {
      INFO(stem, ", ", room.machine(machine).label());
      const std::string help = room.machine(machine).run().help();
      for (const std::string& command : commandsOf(room.machine(machine))) {
        INFO(command);
        CHECK(help.find(command) != std::string::npos);
      }
      CHECK_FALSE((room.machine(machine).isOnTheRoomCable() && help.find("start Bravo") != std::string::npos));
    }
  }
}

static std::vector<std::string> allCardHelps() {
  std::vector<std::string> helps;
  const RunFolderFiles     runs(CommittedRuns::runFolder());
  const RunCatalogue       catalogue(&runs);
  for (int index = 0; index < catalogue.size(); index++) {
    helps.push_back(catalogue.run(index).help());
  }
  for (const std::string& stem : stemsIn(HELP / "rooms")) {
    const Room room = WebRooms::room(stem + ".json");
    for (int machine = 0; machine < room.size(); machine++) {
      helps.push_back(room.machine(machine).run().help());
    }
  }
  return helps;
}

static std::vector<std::string> allHelps() {
  std::vector<std::string> helps = allCardHelps();
  for (const std::string& text : allHelpTexts()) {
    helps.push_back(text);
  }
  return helps;
}

TEST_CASE("No help sends to a panel of the printer, as the printed sheets are in the card of the Alto that prints") {
  for (const std::string& help : allHelps()) {
    INFO(help);
    CHECK(help.find("Printer panel") == std::string::npos);
    CHECK(help.find("right panel has them") == std::string::npos);
  }
}

TEST_CASE("A help that says the printed sheets can be kept as PNG says that it is on the web, as the iOS app keeps them only as PDF") {
  const std::string png = "as PNG";
  for (const std::string& help : allHelps()) {
    for (std::size_t at = help.find(png); at != std::string::npos; at = help.find(png, at + 1)) {
      INFO(help);
      CHECK(help.compare(at, png.size() + 11, "as PNG on the web") == 0);
    }
  }
}

struct DemoWithSnapshots {
  Room        room;
  std::string help;
};

static std::vector<DemoWithSnapshots> demosWithSnapshots() {
  std::vector<DemoWithSnapshots> demos;
  for (const std::string folderName : { "runs", "rooms" }) {
    for (const std::string& stem : stemsIn(RESOURCES / folderName)) {
      const Room room = RoomJSON::read(stem + ".json", folder(RESOURCES / folderName).text(stem + ".json"));
      if (!room.snapshots().empty()) {
        demos.push_back({ room, folder(HELP / folderName).text(stem + ".html") });
      }
    }
  }
  return demos;
}

TEST_CASE("Each snapshot of a demo has a name of its own, short enough for the title bar of an Alto in a room of four") {
  const std::size_t LONGEST = 24;
  for (const DemoWithSnapshots& demo : demosWithSnapshots()) {
    std::set<std::string> names;
    for (const NamedSnapshot& snapshot : demo.room.snapshots()) {
      INFO(demo.room.name(), ": ", snapshot.name());
      CHECK(snapshot.name().size() <= LONGEST);
      CHECK(names.insert(snapshot.name()).second);
    }
  }
}

TEST_CASE("The help of a demo knows each of its snapshots, so it leaves the steps already done in it") {
  for (const DemoWithSnapshots& demo : demosWithSnapshots()) {
    for (const NamedSnapshot& snapshot : demo.room.snapshots()) {
      INFO(snapshot.file());
      CHECK(StepsLeft(demo.help, snapshot.file()).fragment().find("How to do it from scratch") == std::string::npos);
    }
  }
}

TEST_CASE("The steps of a help say first in which snapshots they are, before their Alto and the sentence of their turn") {
  const std::regex markAfterTheAlto("<li data-(machine|turn)[^>]* data-(only|skipped)=[^>]*>");
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      CHECK_FALSE(std::regex_search(folder(HELP / kind).text(stem + ".html"), markAfterTheAlto));
    }
  }
}

TEST_CASE("The help of a demo with snapshots names no step by its number, which changes with the snapshot, nor do the shared sections it includes") {
  for (const DemoWithSnapshots& demo : demosWithSnapshots()) {
    INFO(demo.room.name());
    CHECK_FALSE(std::regex_search(demo.help, std::regex("steps? [0-9]")));
    for (const std::string& section : stemsIn(HELP / "shared")) {
      INFO(section);
      CHECK_FALSE((includes(demo.help, section) && std::regex_search(folder(HELP / "shared").text(section + ".html"), std::regex("steps? [0-9]"))));
    }
    for (const NamedSnapshot& snapshot : demo.room.snapshots()) {
      CHECK_FALSE(std::regex_search(snapshot.help(), std::regex("steps? [0-9]")));
    }
  }
}

TEST_CASE("The card of the only Alto of a run has the numbered steps of its help, whole, or none when it has none of its own") {
  for (const std::string& stem : stemsIn(HELP / "runs")) {
    INFO(stem);
    const std::string text  = "\n" + folder(HELP / "runs").text(stem + ".html");
    const HelpTurns   turns = HelpText(text).turns({ stem });
    CHECK(turns.size() == (text.find("\n<ol>") == std::string::npos ? 0 : 1));
    CHECK(closesEveryTagInOrder(turns.inTheCards()));
  }
}

static std::vector<std::string> typedFrom(const std::string& demo, const std::string& snapshotFile) {
  return commandsByMachine(StepsLeft(folder(HELP / "runs").text(demo + ".html"), snapshotFile).fragment())[0];
}

static bool isIn(const std::vector<std::string>& commands, const std::string& command) {
  return std::find(commands.begin(), commands.end(), command) != commands.end();
}

TEST_CASE("The help of Pygmalion types only what serves in its snapshot: no factorial to evaluate where there is no icon yet, and nothing to start it") {
  const std::vector<std::string> toTeach   = typedFrom("pygmalion", "snapshots/pygmalion-ready-to-teach.snapshot");
  const std::vector<std::string> factorial = typedFrom("pygmalion", "snapshots/pygmalion-factorial-of-3.snapshot");
  CHECK(isIn(typedFrom("pygmalion", ""), "init`"));
  CHECK(toTeach.front() == "'double'`");
  CHECK_FALSE(isIn(toTeach, "Eval (6)`"));
  CHECK(factorial.front() == "Eval (6)`");
  CHECK_FALSE(isIn(factorial, "init`"));
}

static std::vector<std::string> stepsLeftOf(const std::string& demo, const std::string& snapshot) {
  const std::filesystem::path path(demo);
  TextScanner                 steps(TextScanner(StepsLeft(folder(HELP / path.parent_path()).text(path.filename().string() + ".html"), snapshot).fragment()).upTo("<details class=\"skipped\">"));
  std::vector<std::string>    titles;
  steps.through("<ol>");
  steps.through("  <li");
  while (!steps.atEnd()) {
    steps.through("<h3>");
    titles.push_back(steps.upTo("</h3>"));
    steps.through("  <li");
  }
  return titles;
}

TEST_CASE("The help of each demo has, from each of its snapshots, the steps that are left to do in it") {
  const std::map<std::pair<std::string, std::string>, std::vector<std::string>> left = {
    { { "rooms/network-control", "network-control" }, { "Open your eye", "Call the Gateway", "Ask for a name" } },
    { { "rooms/network-grapevine", "network-grapevine-repaired" }, { "Connect to Chelois", "Ask for two groups", "Leave Chelois", "Turn Chelois off", "Ask Aurora" } },
    { { "rooms/network-grapevine-mail", "network-grapevine-mail" }, {} },
    { { "rooms/network-mail", "network-mail" }, {} },
    { { "rooms/network-netexec", "network-netexec" }, { "Bring the Network Executive", "See what the network offers", "Load one of them" } },
    { { "rooms/network-new-alto", "network-new-alto" }, { "See what it is", "Bring the installer", "Erase the disk", "Give it an owner", "Say who you are", "Fetch the list of a new disk", "Fetch all in it", "Open a program that was not there" } },
    { { "rooms/network-office", "network-office" }, {} },
    { { "rooms/network-office", "network-office-busy" }, {} },
    { { "rooms/network-poppy", "network-poppy" }, { "Open the net of documents", "Add a link", "Share it", "Find the link of Alan", "Add one of hers" } },
    { { "rooms/network-telesil", "network-telesil" }, {} },
    { { "rooms/smalltalks", "four-smalltalks-repaired" }, { "Draw with the turtle", "Draw with its turtle", "Do the first demo of Steve Jobs' visit", "Ask it something", "Ask it for a number of 158 digits" } },
    { { "rooms/time-server", "time-server" }, { "Ask for the time" } },
    { { "runs/chrisrock", "chrisrock-ready" }, { "Play it", "Hear only its first voice" } },
    { { "runs/fbrand3", "fbrand3-ready" }, { "Play it", "Hear only its first voice" } },
    { { "runs/feasting", "feasting-ready" }, { "Play it", "Hear two of its voices" } },
    { { "runs/griffin", "griffin-three-altos" }, { "Put the points of a star", "Close it", "Delete it", "Open a picture of PARC", "See the rest", "Leave Griffin" } },
    { { "runs/optical-mouse", "optical-mouse-chip" }, { "Go closer", "See its eyes", "Find the signature", "See what the mouse sees", "Leave" } },
    { { "runs/pygmalion", "pygmalion-ready-to-teach" }, { "Make an icon", "Teach it to double", "Now it does it alone" } },
    { { "runs/pygmalion", "pygmalion-factorial-of-3" }, { "See it think", "The factorial of 6, the one that crashed" } },
    { { "runs/sampling-music", "sampling-music-ready" }, { "Play it", "Give it another sound" } },
    { { "runs/score-editor", "score-editor-song" }, { "Hear it", "Keep it on the disk", "Read it again" } },
    { { "runs/shazam", "shazam-ball" }, { "Draw while it moves", "Keep it on the disk" } },
    { { "runs/shazam", "shazam-basketball" }, { "Draw on the basketball" } },
    { { "runs/simmos", "simmos-ready" }, { "Make a gate of three transistors", "Try it", "A shift register", "A circuit of PARC", "Leave SimMOS" } },
    { { "runs/simpulafns", "simpulafns-eight-polygons" }, { "Add more" } },
    { { "runs/smalltalk-74", "smalltalk-74-repaired" }, { "Ask it something", "Draw with the turtle", "Show the screen of the article" } },
    { { "runs/speech-chip", "speech-chip" }, { "Go closer", "Find the mouth", "Find who drew it", "See what goes in", "See where the voice comes out", "Leave" } },
    { { "runs/twang", "twang-ready" }, { "Play it", "Give it another sound", "Open its curves", "Change the volume" } },
    { { "runs/xmsmall", "xmsmall" }, { "Jobs demo 1: invert a rectangle", "Jobs demo 2: outline text selections", "Jobs demo 3: scroll by the pixel" } },
  };
  size_t snapshots = 0;
  for (const DemoWithSnapshots& demo : demosWithSnapshots()) {
    snapshots += demo.room.snapshots().size();
  }
  CHECK(snapshots == left.size());
  for (const auto& entry : left) {
    INFO(entry.first.first, " ", entry.first.second);
    CHECK(stepsLeftOf(entry.first.first, entry.first.second) == entry.second);
  }
}
