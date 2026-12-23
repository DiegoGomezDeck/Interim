#include "doctest.h"

#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "session/SystemName.hpp"
#include "snapshots/KeptPROMs.hpp"

#include <stdexcept>
#include <string>


static const std::string ALTO_II = "Alto II XM";

static bool haveTheSame(const std::string& prom, const PROMImages& one, const PROMImages& other) {
  bool same = one.size(prom) == other.size(prom);
  for (int address = 0; same && address < one.size(prom); address++) {
    same = one.read(prom, address) == other.read(prom, address);
  }
  return same;
}

TEST_CASE("KeptPROMs keep every PROM of a system, its dispatch PROM too, in bytes and back, with no need of the images they were read from") {
  const AltoSystem&    system = SystemName::named(ALTO_II);
  const PROMImagesFake images = AltoIIPROMImagesFake::running();
  const KeptPROMs      kept(KeptPROMs(system, images).bytes());
  REQUIRE(system.proms() > 0);
  for (int prom = 0; prom < system.proms(); prom++) {
    CHECK(haveTheSame(system.prom(prom), kept, images));
  }
  CHECK(haveTheSame(system.dispatchPROMChip().prom(), kept, images));
}

TEST_CASE("KeptPROMs say which PROM they do not have") {
  const KeptPROMs kept(SystemName::named(ALTO_II), AltoIIPROMImagesFake::running());
  CHECK_THROWS_WITH_AS(kept.size("U99"), "the snapshot has no U99", std::runtime_error);
}
