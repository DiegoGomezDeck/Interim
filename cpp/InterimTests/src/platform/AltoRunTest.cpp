#include "doctest.h"

#include "fakes/AltoIIPROMFolderFake.hpp"
#include "fakes/RunClockFake.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/AltoRun.hpp"
#include "timing/AltoTiming.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>


static const std::filesystem::path RESTRICTED = std::filesystem::temp_directory_path() / "InterimTests-AltoRun";
static const std::string           RESOURCES  = "nowhere";
static const std::filesystem::path WITH_PROMS = RESTRICTED / "with-proms";

static std::string writeRun(const std::string& file, const std::string& json) {
  std::filesystem::create_directories(RESTRICTED);
  std::ofstream run(RESTRICTED / file);
  run << json;
  return (RESTRICTED / file).string();
}

TEST_CASE("AltoRun tells how to use it, and fails, unless it is given a run file, the seconds to run it, maybe an interface and maybe a host address") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string()}, &clock, out, err) != 0);
  CHECK(err.str() == "Usage: ./alto-run.sh <run.json> <seconds> [interface] [host address]\n");
  CHECK(out.str() == "");
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), "a.json"}, &clock, out, err) != 0);
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), "a.json", "1", "en0", "101", "more"}, &clock, out, err) != 0);
}

TEST_CASE("AltoRun tells why it cannot read a run file, and fails") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), (RESTRICTED / "missing.json").string(), "1"}, &clock, out, err) != 0);
  CHECK(err.str() == "alto-run: cannot read the run " + (RESTRICTED / "missing.json").string() + "\n");
}

TEST_CASE("AltoRun refuses a run RunJSON refuses, with its words") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), writeRun("nodrive.json", "{}"), "1"}, &clock, out, err) != 0);
  CHECK(err.str() == "alto-run: the run nodrive.json has no drive0: it names the pack of drive 0, or null\n");
}

TEST_CASE("AltoRun refuses seconds that are not a whole number of them") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), writeRun("blank.json", "{\"drive0\": null}"), "soon"}, &clock, out, err) != 0);
  CHECK(err.str() == "alto-run: \"soon\" is not a whole number of seconds\n");
}

TEST_CASE("AltoRun tells when the interface a run on the UDP cable is to broadcast on is not on this machine, before it builds the Alto") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), writeRun("cabled.json", "{\"ethernet\": \"udp\", \"drive0\": null}"), "1", "no-such-if"}, &clock, out, err) != 0);
  CHECK(err.str() == "alto-run: no interface no-such-if is up with an IPv4 broadcast address\n");
}

TEST_CASE("AltoRun refuses a host address the backplane cannot wire, with the words RunJSON refuses a hostAddress with, before it plugs the Alto into the cable") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), writeRun("misaddressed.json", "{\"ethernet\": \"udp\", \"drive0\": null}"), "1", "no-such-if", "400"}, &clock, out, err) != 0);
  CHECK(err.str() == "alto-run: the host address \"400\": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"\n");
}

TEST_CASE("AltoRun tells when the PROMs of the run's Alto are not in ContrAlto 2's ROM folder of the restricted resources") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESOURCES, RESTRICTED.string(), writeRun("promless.json", "{\"drive0\": null}"), "0"}, &clock, out, err) != 0);
  CHECK(err.str().find("alto-run: no PROM image file " + RESTRICTED.string() + "/contralto2/ROM/") == 0);
}

TEST_CASE("AltoRun runs the cycles an Alto runs in the seconds it is given by its clock, and says how many they were") {
  RunClockFake       clock;
  std::ostringstream out;
  std::ostringstream err;
  AltoIIPROMFolderFake::writeRunning(WITH_PROMS / "contralto2" / "ROM");
  CHECK(AltoRun::run({RESOURCES, WITH_PROMS.string(), writeRun("second.json", "{\"drive0\": null}"), "1"}, &clock, out, err) == 0);
  std::filesystem::remove_all(WITH_PROMS);
  CHECK(err.str() == "");
  CHECK(out.str() == "ran " + std::to_string(AltoTiming::CYCLES_PER_SECOND) + " cycles\n");
  CHECK(clock.nowMillis() == 1000);
}

TEST_CASE("AltoRun runs a run with ROMs of its own, from the resources, where there are no restricted resources") {
  const TemporaryFolder resources;
  RunClockFake          clock;
  std::ostringstream    out;
  std::ostringstream    err;
  const std::string     run = writeRun("sieve.json", "{\"roms\": \"roms/sieve\", \"drive0\": null}");
  CHECK(AltoRun::run({resources.path(), resources.file("restricted"), run, "1"}, &clock, out, err) != 0);
  CHECK(err.str() == "alto-run: no PROM image file " + resources.path() + "/roms/sieve/U55\n");
  AltoIIPROMFolderFake::writeRunningFlat(resources.file("roms/sieve"));
  CHECK(AltoRun::run({resources.path(), resources.file("restricted"), run, "1"}, &clock, out, err) == 0);
  CHECK(out.str() == "ran " + std::to_string(AltoTiming::CYCLES_PER_SECOND) + " cycles\n");
}
