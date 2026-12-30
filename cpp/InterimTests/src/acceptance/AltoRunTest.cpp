#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "fakes/RunClockFake.hpp"
#include "running/AltoRun.hpp"
#include "timing/AltoTiming.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");

TEST_CASE("AltoRun boots the run it is given from the restricted resources and runs it for the seconds it is given without a halt, saying how many cycles it ran" * doctest::skip(WITHOUT_XMSMALL)) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "InterimTests-AltoRunBoot";
  const std::filesystem::path path   = folder / "xmsmall.json";
  std::filesystem::create_directories(folder);
  std::ofstream(path) << "{\"drive0\": \"contralto2/Disks/xmsmall.dsk\"}";
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({InterimResources::folder(), InterimResources::folder() + "/restricted", path.string(), "1"}, &clock, out, err) == 0);
  CHECK(err.str() == "");
  CHECK(out.str() == "ran " + std::to_string(AltoTiming::CYCLES_PER_SECOND) + " cycles\n");
}

TEST_SUITE_END();
