#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/Alto.hpp"
#include "system/AltoIIXMSystem.hpp"


TEST_CASE("Alto is built from the PROM images, the system and the control RAM it runs, and runs the cycles it is asked to") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  Alto                       alto(&proms, &system, &controlRAM);
  alto.run(1000);
  CHECK(alto.cycles() == 1000);
  alto.run(49019);
  CHECK(alto.cycles() == 50019);
  CHECK(!alto.isHalted());
  CHECK(alto.haltReason() == "");
}

TEST_CASE("Alto halts at what its microcode asks and is not emulated yet, tells why, and runs no more cycles") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::refusing();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  Alto                       alto(&proms, &system, &controlRAM);
  alto.run(1000);
  CHECK(alto.isHalted());
  CHECK(alto.haltReason() == "task 0 (emulator) mpc 0: F1 14 not emulated yet");
  CHECK(alto.cycles() == 0);
}

TEST_CASE("Alto makes its main memory with its system: the Alto II XM's has the extended memory banks") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  const Alto                 alto(&proms, &system, &controlRAM);
  CHECK(dynamic_cast<const XMMainMemory*>(alto.mainMemory()) != nullptr);
}

TEST_CASE("Alto gives its frame buffer of 606 by 808 points, all black before the display controller draws") {
  const unsigned short       allBlack = 0177777;
  const PROMImagesFake       proms    = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  const Alto                 alto(&proms, &system, &controlRAM);
  CHECK(alto.frameBuffer().word(FrameBuffer::HEIGHT - 1, 0) == allBlack);
}
