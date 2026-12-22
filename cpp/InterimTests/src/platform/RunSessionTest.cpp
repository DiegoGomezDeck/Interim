#include "doctest.h"

#include "Run.hpp"
#include "RunJSON.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "microcode/Task.hpp"
#include "orbit/OrbitFunctions.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"

#include <sstream>
#include <stdexcept>
#include <string>


static const std::string RESTRICTED = "restricted";

TEST_CASE("RunSession runs the run's Alto on the run's Ethernet host address, which RSNF reads onto BUS[8-15] (manual 3.4, 7.1)") {
  const unsigned int   busNoneRSNFLoadL = (2u << 20) | (016u << 16) | (1u << 10);
  const unsigned short bus              = 0177523;
  const int            cycles           = 10;
  const PROMImagesFake proms            = AltoIIPROMImagesFake::repeating(busNoneRSNFLoadL);
  const Run            run              = RunJSON::read("addressed.json", "{\"drive0\": null, \"hostAddress\": \"123\"}");
  std::ostringstream   out;
  ConsoleSessionHost   host(out);
  RunSession           running(run, &proms, RESTRICTED, &host);
  running.session()->machine()->run(cycles);
  CHECK(running.session()->machine()->processor().registers().l() == bus);
}

TEST_CASE("RunSession of a run with a Trident drive runs an Alto with the Trident board and the drive's pack: the emulator's STARTF with AC0 40B wakes task 3, whose STATUS shows drive 0 on line and ready") {
  const unsigned int                      lFromStatusAt3    = 2u << 20 | 010u << 12 | 1u << 10 | 3u;
  const unsigned short                    notOnLineNotReady = 0006000;
  const unsigned short                    runEnableOn       = 040;
  const int                               startfFromR5      = 5;
  const int                               startCycles       = 12;
  const TridentMicroInstructionMemoryFake microcode(lFromStatusAt3);
  const PROMImagesFake                    proms = AltoIIPROMImagesFake::holding(microcode);
  const Run                               run   = RunJSON::read("trident.json", "{\"drive0\": null, \"trident0\": \"blank T-80\"}");
  std::ostringstream                      out;
  ConsoleSessionHost                      host(out);
  RunSession                              running(run, &proms, RESTRICTED, &host);
  running.session()->machine()->loadableRegisters().loadR(startfFromR5, runEnableOn);
  running.session()->machine()->run(startCycles);
  CHECK(running.session()->machine()->processor().currentTask()                        == Task::TRIDENT_OUTPUT);
  CHECK((running.session()->machine()->processor().registers().l() & notOnLineNotReady) == 0);
}

TEST_CASE("RunSession of a run without Trident drives runs an Alto without the Trident board") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Run            run   = RunJSON::read("diablo.json", "{\"drive0\": null}");
  std::ostringstream   out;
  ConsoleSessionHost   host(out);
  RunSession           running(run, &proms, RESTRICTED, &host);
  CHECK_FALSE(running.session()->machine()->hasTridentBoard());
}

static bool isOrbitTaskOnTheOrbitBoard(const std::string& json) {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  ConsoleSessionHost   host(out);
  RunSession           running(RunJSON::read("printed.json", json), &proms, RESTRICTED, &host);
  return dynamic_cast<const OrbitFunctions*>(running.session()->machine()->taskSpecificFunctions(Task::ORBIT)) != NULL;
}

TEST_CASE("RunSession of a run that prints runs an Alto with a Dover, whose Orbit board gives the Orbit task its functions") {
  CHECK(isOrbitTaskOnTheOrbitBoard("{\"drive0\": null, \"printer\": \"dover\"}"));
}

TEST_CASE("RunSession of a run that does not print runs an Alto with no Orbit board") {
  CHECK_FALSE(isOrbitTaskOnTheOrbitBoard("{\"drive0\": null}"));
}

TEST_CASE("RunSession reads the packs of the run's drives from the restricted resources, and says which it cannot read") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Run            run   = RunJSON::read("missing.json", "{\"drive0\": \"disks/missing.dsk\"}");
  std::ostringstream   out;
  ConsoleSessionHost   host(out);
  CHECK_THROWS_WITH_AS(RunSession(run, &proms, RESTRICTED, &host), "no disk pack image file restricted/disks/missing.dsk", std::runtime_error);
}
