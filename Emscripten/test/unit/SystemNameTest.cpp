#include "doctest.h"

#include "SystemName.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/AltoIIConstantPROMs.hpp"
#include "cpu/AltoIIMicrocodePROMs.hpp"
#include "cpu/AltoIIXMSystemType.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>


TEST_CASE("SystemName names the Alto II XM, the standard Alto of AltoAlan, Alto II XM: its microcode and constant PROMs, its system type and its main memory") {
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
  CHECK(altoIIXM.promNames() == proms);
}

TEST_CASE("SystemName refuses a system it does not know, saying the systems it knows") {
  CHECK_THROWS_WITH_AS(SystemName::named("Alto III"), "no Alto III: it is Alto II XM", std::invalid_argument);
}
