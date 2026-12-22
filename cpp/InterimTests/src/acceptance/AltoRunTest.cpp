#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "running/AltoRun.hpp"
#include "running/SteadyRunClock.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");

TEST_CASE("AltoRun boots the run it is given from the restricted resources and runs it for the seconds it is given, at real time, saying how many cycles it ran" * doctest::skip(WITHOUT_XMSMALL)) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "InterimTests-AltoRunBoot";
  const std::filesystem::path path   = folder / "xmsmall.json";
  std::filesystem::create_directories(folder);
  std::ofstream(path) << "{\"drive0\": \"contralto2/Disks/xmsmall.dsk\"}";
  SteadyRunClock     clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({InterimResources::folder() + "/restricted", path.string(), "1"}, &clock, out, err) == 0);
  CHECK(err.str() == "");
  const std::string said   = out.str();
  const long long   cycles = std::stoll(said.substr(said.find("ran ") + 4));
  CHECK(said.find("halted") == std::string::npos);
  CHECK(cycles > 5000000);
  CHECK(cycles < 6500000);
}

TEST_SUITE_END();
