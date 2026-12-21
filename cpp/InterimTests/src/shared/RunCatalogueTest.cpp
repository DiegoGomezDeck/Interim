#include "doctest.h"

#include "RunCatalogue.hpp"
#include "fakes/RunFolderFake.hpp"

#include <string>


static std::string runNamed(const std::string& name) {
  return "{\"name\": \"" + name + "\", \"drive0\": null}";
}

TEST_CASE("RunCatalogue has the runs of its folder's run files, each with its file name") {
  RunFolderFake folder;
  folder.add("games.json", runNamed("Games"));
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 1);
  CHECK(catalogue.run(0).name() == "Games");
  CHECK(catalogue.run(0).file() == "games.json");
}

TEST_CASE("RunCatalogue sorts the runs by file name, as tools/list-runs.sh lists them for the web launcher") {
  RunFolderFake folder;
  folder.add("xmsmall.json", runNamed("Executive and Smalltalk-76"));
  folder.add("games.json", runNamed("Games"));
  folder.add("st80-maststlk.json", runNamed("Smalltalk-80"));
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 3);
  CHECK(catalogue.run(0).file() == "games.json");
  CHECK(catalogue.run(1).file() == "st80-maststlk.json");
  CHECK(catalogue.run(2).file() == "xmsmall.json");
}

TEST_CASE("RunCatalogue sorts the file names by their UTF-8 bytes as C++ compares them: capitals before small letters and the names not in ASCII after them") {
  RunFolderFake folder;
  folder.add("\xF0\x9F\x8E\xAE.json", runNamed("Game controller"));
  folder.add("\xEF\xBD\x9A.json", runNamed("Fullwidth z"));
  folder.add("\xC3\xA9.json", runNamed("E acute"));
  folder.add("z.json", runNamed("Z"));
  folder.add("games.json", runNamed("Games"));
  folder.add("Games.json", runNamed("Capital games"));
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 6);
  CHECK(catalogue.run(0).file() == "Games.json");
  CHECK(catalogue.run(1).file() == "games.json");
  CHECK(catalogue.run(2).file() == "z.json");
  CHECK(catalogue.run(3).file() == "\xC3\xA9.json");
  CHECK(catalogue.run(4).file() == "\xEF\xBD\x9A.json");
  CHECK(catalogue.run(5).file() == "\xF0\x9F\x8E\xAE.json");
}

TEST_CASE("RunCatalogue leaves out the web launcher's index.json, the files that are not .json and the hidden ones") {
  RunFolderFake folder;
  folder.add("index.json", "[\"games.json\"]");
  folder.add("README", "runs");
  folder.add("games.json.orig", runNamed("Old games"));
  folder.add(".games.json", runNamed("Hidden games"));
  folder.add("games.json", runNamed("Games"));
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 1);
  CHECK(catalogue.run(0).file() == "games.json");
  CHECK(catalogue.problems().empty());
}

TEST_CASE("RunCatalogue leaves out a run it cannot read and tells why, as alto.html refuses it") {
  RunFolderFake folder;
  folder.add("broken.json", "{\"name\": ");
  folder.add("empty.json", "{\"name\": \"Empty\"}");
  folder.addUnreadable("gone.json");
  folder.add("games.json", runNamed("Games"));
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 1);
  CHECK(catalogue.run(0).file() == "games.json");
  REQUIRE(catalogue.problems().size() == 3);
  CHECK(catalogue.problems()[0] == "the run broken.json is not JSON (expected a string, true, false, null or a list at character 10)");
  CHECK(catalogue.problems()[1] == "the run empty.json has no drive0: it names the pack of drive 0, or null");
  CHECK(catalogue.problems()[2] == "no run file gone.json");
}

TEST_CASE("RunCatalogue of a folder with no run is empty") {
  const RunFolderFake folder;
  const RunCatalogue  catalogue(&folder);
  CHECK(catalogue.size() == 0);
  CHECK(catalogue.problems().empty());
}

TEST_CASE("RunCatalogue of a folder it cannot list is empty and tells why") {
  RunFolderFake folder;
  folder.failToList("no run folder /app/runs");
  const RunCatalogue catalogue(&folder);
  CHECK(catalogue.size() == 0);
  REQUIRE(catalogue.problems().size() == 1);
  CHECK(catalogue.problems()[0] == "no run folder /app/runs");
}

TEST_CASE("RunCatalogue finds a run by its file, as a room names the runs of its Altos") {
  RunFolderFake folder;
  folder.add("music.json", runNamed("Smalltalk-72 Music System"));
  folder.add("xmsmall.json", runNamed("Executive and Smalltalk-76"));
  const RunCatalogue catalogue(&folder);
  CHECK(catalogue.hasFile("xmsmall.json"));
  CHECK(catalogue.runOfFile("xmsmall.json").name() == "Executive and Smalltalk-76");
  CHECK(catalogue.runOfFile("music.json").name() == "Smalltalk-72 Music System");
}

TEST_CASE("RunCatalogue has no file it left out or its folder lacks") {
  RunFolderFake folder;
  folder.add("broken.json", "{\"name\": ");
  const RunCatalogue catalogue(&folder);
  CHECK_FALSE(catalogue.hasFile("broken.json"));
  CHECK_FALSE(catalogue.hasFile("games.json"));
}
