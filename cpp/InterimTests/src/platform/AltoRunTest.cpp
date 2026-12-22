#include "doctest.h"

#include "running/AltoRun.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>


static const std::filesystem::path RESTRICTED = std::filesystem::temp_directory_path() / "InterimTests-AltoRun";

static std::string writeRun(const std::string& file, const std::string& json) {
  std::filesystem::create_directories(RESTRICTED);
  std::ofstream run(RESTRICTED / file);
  run << json;
  return (RESTRICTED / file).string();
}

TEST_CASE("AltoRun tells how to use it, and fails, unless it is given a run file, the seconds to run it, maybe an interface and maybe a host address") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESTRICTED.string()}, out, err) != 0);
  CHECK(err.str() == "Usage: ./alto-run.sh <run.json> <seconds> [interface] [host address]\n");
  CHECK(out.str() == "");
  CHECK(AltoRun::run({RESTRICTED.string(), "a.json"}, out, err) != 0);
  CHECK(AltoRun::run({RESTRICTED.string(), "a.json", "1", "en0", "101", "more"}, out, err) != 0);
}

TEST_CASE("AltoRun tells why it cannot read a run file, and fails") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESTRICTED.string(), (RESTRICTED / "missing.json").string(), "1"}, out, err) != 0);
  CHECK(err.str() == "alto-run: cannot read the run " + (RESTRICTED / "missing.json").string() + "\n");
}

TEST_CASE("AltoRun refuses a run RunJSON refuses, with its words") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESTRICTED.string(), writeRun("nodrive.json", "{}"), "1"}, out, err) != 0);
  CHECK(err.str() == "alto-run: the run nodrive.json has no drive0: it names the pack of drive 0, or null\n");
}

TEST_CASE("AltoRun refuses seconds that are not a whole number of them") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESTRICTED.string(), writeRun("blank.json", "{\"drive0\": null}"), "soon"}, out, err) != 0);
  CHECK(err.str() == "alto-run: \"soon\" is not a whole number of seconds\n");
}

TEST_CASE("AltoRun tells when the interface a run on the UDP cable is to broadcast on is not on this machine, before it builds the Alto") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESTRICTED.string(), writeRun("cabled.json", "{\"ethernet\": \"udp\", \"drive0\": null}"), "1", "no-such-if"}, out, err) != 0);
  CHECK(err.str() == "alto-run: no interface no-such-if is up with an IPv4 broadcast address\n");
}

TEST_CASE("AltoRun refuses a host address the backplane cannot wire, with the words RunJSON refuses a hostAddress with, before it plugs the Alto into the cable") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESTRICTED.string(), writeRun("misaddressed.json", "{\"ethernet\": \"udp\", \"drive0\": null}"), "1", "no-such-if", "400"}, out, err) != 0);
  CHECK(err.str() == "alto-run: the host address \"400\": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"\n");
}

TEST_CASE("AltoRun tells when the PROMs of the run's Alto are not in ContrAlto 2's ROM folder of the restricted resources") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AltoRun::run({RESTRICTED.string(), writeRun("promless.json", "{\"drive0\": null}"), "0"}, out, err) != 0);
  CHECK(err.str().find("alto-run: no PROM image file " + RESTRICTED.string() + "/contralto2/ROM/") == 0);
}
