#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "orbit/NoROSAdapter.hpp"
#include "orbit/OrbitController.hpp"
#include "orbit/OrbitFunctions.hpp"
#include "timing/Scheduler.hpp"


static const int            F1_OFFSET = 16;
static const unsigned short RESET     = 1;
static const int            NEXT_7    = 4;
static const int            NONE      = 0;

static MicroInstruction withF1(SpecialFunction1 f1) {
  return MicroInstruction((unsigned int) f1 << F1_OFFSET);
}

TEST_CASE("OrbitFunctions puts OrbitStatus, F1 17B, on the BUS by AND and answers NEXT[7], modifier 4, while IACS is off (Orbit guide 1.9 and figure 1-6; orbitmc.mu ORBITSTATUS)") {
  const unsigned short stableROS = 0000040;
  const unsigned short bus       = 0177777;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  OrbitFunctions       functions(&orbit);
  orbit.control(RESET);
  CHECK(functions.busAND(withF1(OrbitFunctions::ORBITSTATUS)) == stableROS);
  CHECK(functions.executeF1(OrbitFunctions::ORBITSTATUS, bus) == NEXT_7);
  orbit.dbcWidthSet(0);
  CHECK(functions.executeF1(OrbitFunctions::ORBITSTATUS, bus) == NONE);
}
