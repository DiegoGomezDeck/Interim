#include "doctest.h"

#include "FetchedRunFolder.hpp"
#include "RunCatalogue.hpp"

#include <stdexcept>
#include <string>
#include <vector>


TEST_CASE("FetchedRunFolder names the run files the page fetched, in the order it was given them") {
  FetchedRunFolder folder;
  folder.add("runs/xmsmall.json", "{\"drive0\": null}");
  folder.add("runs/games.json", "{\"drive0\": null}");
  CHECK(folder.fileNames() == std::vector<std::string>({"runs/xmsmall.json", "runs/games.json"}));
}

TEST_CASE("FetchedRunFolder is made of the files the page fetched and their texts, one by one") {
  const FetchedRunFolder folder({ "runs/xmsmall.json", "runs/games.json" }, { "{\"drive0\": null}", "{\"name\": \"Games\", \"drive0\": null}" });
  CHECK(folder.fileNames() == std::vector<std::string>({"runs/xmsmall.json", "runs/games.json"}));
  CHECK(folder.text("runs/games.json") == "{\"name\": \"Games\", \"drive0\": null}");
}

TEST_CASE("FetchedRunFolder refuses a file with no text") {
  CHECK_THROWS_AS(FetchedRunFolder({ "runs/xmsmall.json", "runs/games.json" }, { "{}" }), std::out_of_range);
}

TEST_CASE("FetchedRunFolder gives the text the page fetched for each run file") {
  FetchedRunFolder folder;
  folder.add("runs/games.json", "{\"name\": \"Games\", \"drive0\": null}");
  CHECK(folder.text("runs/games.json") == "{\"name\": \"Games\", \"drive0\": null}");
}

TEST_CASE("FetchedRunFolder refuses a run file the page did not fetch") {
  const FetchedRunFolder folder;
  CHECK_THROWS_WITH_AS(folder.text("runs/gone.json"), "no run file runs/gone.json", std::runtime_error);
}

TEST_CASE("FetchedRunFolder is a folder a RunCatalogue reads, which names each run after its file in the folder of the page") {
  FetchedRunFolder folder;
  folder.add("runs/games.json", "{\"drive0\": null}");
  folder.add("runs/broken.json", "{");
  const RunCatalogue catalogue(&folder);
  REQUIRE(catalogue.size() == 1);
  CHECK(catalogue.run(0).name() == "runs/games");
  CHECK(catalogue.problems() == std::vector<std::string>({"the run runs/broken.json is not JSON (expected \" at character 2)"}));
}
