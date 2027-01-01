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

TEST_CASE("RunCatalogue has each run as a room of one Alto, with the snapshots its file names") {
  RunFolderFake folder;
  folder.add("games.json", runNamed("Games"));
  folder.add("ready.json", "{\"name\": \"Ready\", \"drive0\": null, \"snapshots\": [{\"label\": \"Drawn\", \"file\": \"snapshots/drawn.snapshot\"}]}");
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 2);
  CHECK(catalogue.room(0).name() == "Games");
  CHECK(catalogue.room(0).snapshots().empty());
  CHECK(catalogue.room(1).size() == 1);
  REQUIRE(catalogue.room(1).snapshots().size() == 1);
  CHECK(catalogue.room(1).snapshots()[0].file() == "snapshots/drawn.snapshot");
}

TEST_CASE("RunCatalogue has each run as a room with the backport label its file says, and leaves out a run whose backport is wrong") {
  RunFolderFake folder;
  folder.add("tex.json", "{\"backport\": \"partial\", \"drive0\": null}");
  folder.add("wrong.json", "{\"backport\": \"half\", \"drive0\": null}");
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 1);
  CHECK(catalogue.room(0).backportLabel() == "Partial backport");
  CHECK(catalogue.problems() == std::vector<std::string>{"the run wrong.json says backport \"half\": it is \"full\" or \"partial\""});
}

TEST_CASE("RunCatalogue leaves out a run whose snapshots are wrong and says so") {
  RunFolderFake folder;
  folder.add("ready.json", "{\"drive0\": null, \"snapshots\": [{\"label\": \"Drawn\"}]}");
  const RunCatalogue catalogue(&folder);
  CHECK(catalogue.size() == 0);
  CHECK(catalogue.problems().size() == 1);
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

TEST_CASE("RunCatalogue leaves out a run it cannot read and tells why") {
  RunFolderFake folder;
  folder.add("broken.json", "{\"name\": ");
  folder.add("empty.json", "{\"name\": \"Empty\"}");
  folder.addUnreadable("gone.json");
  folder.add("games.json", runNamed("Games"));
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 1);
  CHECK(catalogue.run(0).file() == "games.json");
  REQUIRE(catalogue.problems().size() == 3);
  CHECK(catalogue.problems()[0] == "the run broken.json is not JSON (expected a string, true, false, null, an object or a list at character 10)");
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
