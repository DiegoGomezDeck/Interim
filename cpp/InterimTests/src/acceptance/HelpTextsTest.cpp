#include "doctest.h"

#include "acceptance/CommittedRuns.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "help/HelpText.hpp"
#include "help/TextScanner.hpp"

#include <algorithm>
#include <filesystem>
#include <set>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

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
  std::vector<std::string> texts;
  for (const char* kind : { "rooms", "runs", "shared" }) {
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
  for (const std::string& tag : tagsOf(text)) {
    TextScanner scanner(tag);
    if (scanner.skip("li data-machine=\"")) {
      last = std::max(last, (size_t) std::stoul(scanner.upTo("\"")));
    }
  }
  return last;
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

static bool usesIvysPack(const std::filesystem::path& file) {
  return folder(file.parent_path()).text(file.filename().string()).find("ivy.dsk300") != std::string::npos;
}

TEST_CASE("Every help text says how to get the disks it needs, which are not in git, and the one that uses Ivy's pack how to build it") {
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      const std::string text = folder(HELP / kind).text(stem + ".html");
      CHECK(includes(text, "disks"));
      CHECK(includes(text, "ivy-pack") == usesIvysPack(RESOURCES / kind / (stem + ".json")));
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

TEST_CASE("No help text lists commands to type outside its steps, as the card of the Alto has the list") {
  for (const char* kind : { "rooms", "runs" }) {
    for (const std::string& stem : stemsIn(HELP / kind)) {
      INFO(stem);
      CHECK_FALSE(listsCommandsOutsideTheSteps(folder(HELP / kind).text(stem + ".html")));
    }
  }
}

TEST_SUITE_END();
