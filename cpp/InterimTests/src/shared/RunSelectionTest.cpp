#include "doctest.h"

#include "RunCatalogue.hpp"
#include "RunSelection.hpp"
#include "fakes/RunFolderFake.hpp"

#include <string>


static std::string runNamed(const std::string& name) {
  return "{\"name\": \"" + name + "\", \"drive0\": null}";
}

static std::string featuredRunNamed(const std::string& name) {
  return "{\"name\": \"" + name + "\", \"featured\": true, \"drive0\": null}";
}

static void addFourRunsTwoFeatured(RunFolderFake& folder) {
  folder.add("animation.json", runNamed("Animation"));
  folder.add("games.json", featuredRunNamed("Games"));
  folder.add("josh.json", runNamed("Josh"));
  folder.add("xmsmall.json", featuredRunNamed("Smalltalk-76"));
}

TEST_CASE("RunSelection shows only the featured runs of its catalogue, in the catalogue's order") {
  RunFolderFake folder;
  addFourRunsTwoFeatured(folder);
  const RunCatalogue catalogue(&folder);
  const RunSelection selection(&catalogue);
  CHECK_FALSE(selection.showsAll());
  REQUIRE(selection.size() == 2);
  CHECK(selection.run(0).name() == "Games");
  CHECK(selection.run(1).name() == "Smalltalk-76");
}

TEST_CASE("RunSelection gives the catalogue index of the run of each row, the index a host boots") {
  RunFolderFake folder;
  addFourRunsTwoFeatured(folder);
  const RunCatalogue catalogue(&folder);
  const RunSelection selection(&catalogue);
  CHECK(selection.catalogueIndex(0) == 1);
  CHECK(selection.catalogueIndex(1) == 3);
}

TEST_CASE("RunSelection offers to show all the runs, saying how many there are") {
  RunFolderFake folder;
  addFourRunsTwoFeatured(folder);
  const RunCatalogue catalogue(&folder);
  const RunSelection selection(&catalogue);
  CHECK(selection.canToggle());
  CHECK(selection.toggleTitle() == "Show all runs (4)");
}

TEST_CASE("RunSelection toggled shows every run of its catalogue, and offers to show the featured runs again") {
  RunFolderFake folder;
  addFourRunsTwoFeatured(folder);
  const RunCatalogue catalogue(&folder);
  RunSelection       selection(&catalogue);
  selection.toggle();
  CHECK(selection.showsAll());
  REQUIRE(selection.size() == 4);
  CHECK(selection.run(0).name() == "Animation");
  CHECK(selection.run(3).name() == "Smalltalk-76");
  CHECK(selection.catalogueIndex(2) == 2);
  CHECK(selection.canToggle());
  CHECK(selection.toggleTitle() == "Show featured runs");
}

TEST_CASE("RunSelection toggled twice shows the featured runs again") {
  RunFolderFake folder;
  addFourRunsTwoFeatured(folder);
  const RunCatalogue catalogue(&folder);
  RunSelection       selection(&catalogue);
  selection.toggle();
  selection.toggle();
  CHECK_FALSE(selection.showsAll());
  CHECK(selection.size() == 2);
  CHECK(selection.toggleTitle() == "Show all runs (4)");
}

TEST_CASE("RunSelection of a catalogue with no featured run shows every run and offers nothing to toggle") {
  RunFolderFake folder;
  folder.add("games.json", runNamed("Games"));
  folder.add("josh.json", runNamed("Josh"));
  const RunCatalogue catalogue(&folder);
  RunSelection       selection(&catalogue);
  CHECK(selection.showsAll());
  CHECK(selection.size() == 2);
  CHECK_FALSE(selection.canToggle());
  selection.toggle();
  CHECK(selection.showsAll());
  CHECK(selection.size() == 2);
}

TEST_CASE("RunSelection of a catalogue whose runs are all featured shows them all and offers nothing to toggle") {
  RunFolderFake folder;
  folder.add("games.json", featuredRunNamed("Games"));
  const RunCatalogue catalogue(&folder);
  const RunSelection selection(&catalogue);
  CHECK(selection.size() == 1);
  CHECK_FALSE(selection.canToggle());
}

TEST_CASE("RunSelection of an empty catalogue shows no run and offers nothing to toggle") {
  const RunFolderFake folder;
  const RunCatalogue  catalogue(&folder);
  const RunSelection  selection(&catalogue);
  CHECK(selection.size() == 0);
  CHECK_FALSE(selection.canToggle());
}

static std::string runOnTheUDPCableNamed(const std::string& name, bool featured) {
  return "{\"name\": \"" + name + "\", \"featured\": " + (featured ? "true" : "false") + ", \"ethernet\": \"udp\", \"drive0\": null}";
}

static void addFourRunsTwoOnTheUDPCable(RunFolderFake& folder) {
  folder.add("cabled.json", runOnTheUDPCableNamed("Cabled", true));
  folder.add("diag.json", runOnTheUDPCableNamed("Diag", false));
  folder.add("games.json", featuredRunNamed("Games"));
  folder.add("josh.json", runNamed("Josh"));
}

TEST_CASE("RunSelection of a catalogue keeps the runs on the UDP cable, as a host with UDP runs them") {
  RunFolderFake folder;
  addFourRunsTwoOnTheUDPCable(folder);
  const RunCatalogue catalogue(&folder);
  RunSelection       selection(&catalogue);
  CHECK(selection.size() == 2);
  CHECK(selection.toggleTitle() == "Show all runs (4)");
  selection.toggle();
  CHECK(selection.size() == 4);
}

TEST_CASE("RunSelection without the UDP cable leaves out the runs on the UDP cable, featured or not, and does not count them") {
  RunFolderFake folder;
  addFourRunsTwoOnTheUDPCable(folder);
  const RunCatalogue catalogue(&folder);
  RunSelection       selection = RunSelection::withoutTheUDPCable(&catalogue);
  REQUIRE(selection.size() == 1);
  CHECK(selection.run(0).name() == "Games");
  CHECK(selection.catalogueIndex(0) == 2);
  CHECK(selection.toggleTitle() == "Show all runs (2)");
  selection.toggle();
  REQUIRE(selection.size() == 2);
  CHECK(selection.run(1).name() == "Josh");
  CHECK(selection.catalogueIndex(1) == 3);
}

TEST_CASE("RunSelection without the UDP cable of a catalogue whose only featured run is on the cable shows every other run and offers nothing to toggle") {
  RunFolderFake folder;
  folder.add("cabled.json", runOnTheUDPCableNamed("Cabled", true));
  folder.add("games.json", runNamed("Games"));
  const RunCatalogue catalogue(&folder);
  const RunSelection selection = RunSelection::withoutTheUDPCable(&catalogue);
  CHECK(selection.showsAll());
  REQUIRE(selection.size() == 1);
  CHECK(selection.run(0).name() == "Games");
  CHECK_FALSE(selection.canToggle());
}
