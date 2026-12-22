#include "doctest.h"

#include "RunJSON.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "microcode/Task.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunPacks.hpp"
#include "session/InterimSession.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "trident/TridentFunctions.hpp"

#include <sstream>


static const unsigned int   L_FROM_STATUS_AT_3   = MicroWords::bs(BusSource::NONE) | MicroWords::f2(TridentFunctions::STATUS) | MicroWords::LOAD_L | MicroWords::next(3);
static const unsigned short NOT_ON_LINE_OR_READY = 0006000;
static const unsigned short RUN_ENABLE_ON        = 040;
static const int            STARTF_FROM_R5       = 5;
static const int            TRIDENT_START_CYCLES = 12;

TEST_CASE("RunPacks of a run with a Trident drive loads the drive's pack into the session's Trident board: the emulator's STARTF with AC0 40B wakes task 3, whose STATUS shows drive 0 on line and ready") {
  const TridentMicroInstructionMemoryFake microcode(L_FROM_STATUS_AT_3);
  const PROMImagesFake                    proms = AltoIIPROMImagesFake::holding(microcode);
  const AltoIIXMSystem                    system;
  const OneKRAMConfiguration              controlRAM;
  std::ostringstream                      out;
  MillisClockFake                         clock;
  ConsoleSessionHost                      host(&clock, out);
  InterimSession                          session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::withTrident(), &host);
  const RunPacks                          packs(RunJSON::read("trident.json", "{\"drive0\": null, \"trident0\": \"blank T-80\"}"), "restricted");
  packs.loadInto(&session);
  session.machine()->loadableRegisters().loadR(STARTF_FROM_R5, RUN_ENABLE_ON);
  session.machine()->run(TRIDENT_START_CYCLES);
  CHECK(session.machine()->processor().currentTask()                          == Task::TRIDENT_OUTPUT);
  CHECK((session.machine()->processor().registers().l() & NOT_ON_LINE_OR_READY) == 0);
}
