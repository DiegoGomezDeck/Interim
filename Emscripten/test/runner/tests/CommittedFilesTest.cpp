#include "doctest.h"

#include "CommittedFiles.hpp"
#include "TemporaryFolder.hpp"


TEST_CASE("CommittedFiles reads each JSON file of a folder, as runs/ or rooms/, but index.json, sorted by file name, as its text and as JSON") {
  const TemporaryFolder app;
  app.makeFolder("runs");
  app.write("runs/st76.json", "{\"name\":\"ST76\"}");
  app.write("runs/index.json", "[\"st76.json\",\"games.json\"]");
  app.write("runs/games.json", "{\"name\":\"Games\",\"featured\":true}");
  app.write("runs/notes.txt", "not a run");
  const std::vector<CommittedFiles::File> runs = CommittedFiles(app.path() + "/runs").all();
  REQUIRE(runs.size() == 2);
  CHECK(runs[0].file == "games.json");
  CHECK(runs[0].text == "{\"name\":\"Games\",\"featured\":true}");
  CHECK(runs[0].json["featured"].asBoolean());
  CHECK(runs[1].file == "st76.json");
  CHECK(runs[1].json["name"].asString() == "ST76");
}

TEST_CASE("CommittedFiles finds a file by its name") {
  const TemporaryFolder app;
  app.makeFolder("runs");
  app.write("runs/music.json", "{\"system\":\"Alto I\"}");
  CHECK(CommittedFiles(app.path() + "/runs").named("music.json")["system"].asString() == "Alto I");
  CHECK(CommittedFiles(app.path() + "/runs").named("missing.json").isNull());
}
