#include "doctest.h"

#include "TestBuild.hpp"


TEST_CASE("TestBuild gives the files of the page's build and of the checkout's restricted resources") {
  const TestBuild build("/repo/build/InterimEmscripten/release", "/repo/resources");
  CHECK(build.app("runs/games.json") == "/repo/build/InterimEmscripten/release/app/runs/games.json");
  CHECK(build.test("InterimEmscriptenUnitTests.js") == "/repo/build/InterimEmscripten/release/test/InterimEmscriptenUnitTests.js");
  CHECK(build.restricted("contralto2/Disks/xmsmall.dsk") == "/repo/resources/restricted/contralto2/Disks/xmsmall.dsk");
  CHECK(build.output("xmsmall-screen.png") == "/repo/build/InterimEmscripten/release/xmsmall-screen.png");
  CHECK(build.resources() == "/repo/resources");
}

TEST_CASE("TestBuild tells a debug build, too slow for real time, by the name of its folder") {
  CHECK(TestBuild("/repo/build/InterimEmscripten/debug", "/r").isDebug());
  CHECK(TestBuild("/repo/build/InterimEmscripten/debug/", "/r").isDebug());
  CHECK_FALSE(TestBuild("/repo/build/InterimEmscripten/release", "/r").isDebug());
}
