#include "doctest.h"

#include "CommittedRuns.hpp"
#include "TemporaryFolder.hpp"


TEST_CASE("CommittedRuns reads each run file of runs/ but index.json, sorted by file name, as its text and as JSON") {
  const TemporaryFolder app;
  app.makeFolder("runs");
  app.write("runs/st76.json", "{\"name\":\"ST76\"}");
  app.write("runs/index.json", "[\"st76.json\",\"games.json\"]");
  app.write("runs/games.json", "{\"name\":\"Games\",\"featured\":true}");
  app.write("runs/notes.txt", "not a run");
  const std::vector<CommittedRuns::Run> runs = CommittedRuns(app.path() + "/runs").all();
  REQUIRE(runs.size() == 2);
  CHECK(runs[0].file == "games.json");
  CHECK(runs[0].text == "{\"name\":\"Games\",\"featured\":true}");
  CHECK(runs[0].run["featured"].asBoolean());
  CHECK(runs[1].file == "st76.json");
  CHECK(runs[1].run["name"].asString() == "ST76");
}

TEST_CASE("CommittedRuns finds a run by its file name") {
  const TemporaryFolder app;
  app.makeFolder("runs");
  app.write("runs/music.json", "{\"system\":\"Alto I\"}");
  CHECK(CommittedRuns(app.path() + "/runs").named("music.json")["system"].asString() == "Alto I");
  CHECK(CommittedRuns(app.path() + "/runs").named("missing.json").isNull());
}
