#include "doctest.h"

#include "audio/AudioDAC.hpp"
#include "cpu/AltoIConstantPROMs.hpp"
#include "cpu/AltoIIConstantPROMs.hpp"
#include "cpu/AltoIIMicrocodePROMs.hpp"
#include "cpu/AltoIMicrocodePROMs.hpp"
#include "input/InputDevices.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "memory/XMMainMemory.hpp"
#include "session/SystemName.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "system/AltoISystemType.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>


static std::vector<std::string> promNames(const AltoSystem& system) {
  std::vector<std::string> names;
  for (int prom = 0; prom < system.proms(); prom++) {
    names.push_back(system.prom(prom));
  }
  return names;
}

TEST_CASE("SystemName names the Alto II XM, the standard Alto of Interim, Alto II XM: its microcode and constant PROMs, its system type and its main memory") {
  const AltoSystem& altoIIXM = SystemName::named("Alto II XM");
  InputDevices      devices;
  AudioDAC          dac(&devices);
  const std::unique_ptr<MainMemory> mainMemory(altoIIXM.newMainMemory(&dac));
  CHECK(dynamic_cast<const AltoIIMicrocodePROMs*>(&altoIIXM.microcodePROMs()) != nullptr);
  CHECK(dynamic_cast<const AltoIIConstantPROMs*>(&altoIIXM.constantPROMs()) != nullptr);
  CHECK(dynamic_cast<const AltoIIXMSystemType*>(&altoIIXM.systemType()) != nullptr);
  CHECK(dynamic_cast<const XMMainMemory*>(mainMemory.get()) != nullptr);
}

TEST_CASE("SystemName's Alto II XM reads its PROMs, the twelve of ContrAlto 2's ROM/AltoII folder, from AltoII") {
  const AltoSystem&              altoIIXM = SystemName::named("Alto II XM");
  const std::vector<std::string> proms    = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3" };
  CHECK(altoIIXM.promFolder() == "AltoII");
  CHECK(promNames(altoIIXM) == proms);
}

TEST_CASE("SystemName names the Alto I, which the Smalltalk-72 Music System needs, Alto I: its v23 microcode and constant PROMs, its system type and its 64K main memory") {
  const AltoSystem& altoI = SystemName::named("Alto I");
  InputDevices      devices;
  AudioDAC          dac(&devices);
  const std::unique_ptr<MainMemory> mainMemory(altoI.newMainMemory(&dac));
  CHECK(dynamic_cast<const AltoIMicrocodePROMs*>(&altoI.microcodePROMs()) != nullptr);
  CHECK(dynamic_cast<const AltoIConstantPROMs*>(&altoI.constantPROMs()) != nullptr);
  CHECK(dynamic_cast<const AltoISystemType*>(&altoI.systemType()) != nullptr);
  CHECK(dynamic_cast<const AltoIMainMemory*>(mainMemory.get()) != nullptr);
}

TEST_CASE("SystemName's Alto I reads its PROMs, the 32 microcode and 4 constant PROMs of ContrAlto 2's ROM/AltoI folder, from AltoI") {
  const AltoSystem&        altoI = SystemName::named("Alto I");
  std::vector<std::string> proms;
  for (int prom = 0; prom < 040; prom++) {
    proms.push_back(std::string(1, (char) ('0' + prom / 010)) + std::string(1, (char) ('0' + prom % 010)) + "_23.BIN");
  }
  for (int prom = 0; prom < 4; prom++) {
    proms.push_back("C" + std::to_string(prom) + "_23.BIN");
  }
  CHECK(altoI.promFolder() == "AltoI");
  CHECK(promNames(altoI) == proms);
}

TEST_CASE("SystemName refuses a system it does not know, saying the systems it knows") {
  CHECK_THROWS_WITH_AS(SystemName::named("Alto III"), "no Alto III: it is Alto I or Alto II XM", std::invalid_argument);
}
