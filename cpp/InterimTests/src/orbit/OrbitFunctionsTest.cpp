#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "microcode/Task.hpp"
#include "fakes/ROSAdapterFake.hpp"
#include "orbit/NoROSAdapter.hpp"
#include "orbit/OrbitController.hpp"
#include "orbit/OrbitFunctions.hpp"
#include "timing/Scheduler.hpp"

#include <vector>


static const int            BS_OFFSET = 20;
static const int            F1_OFFSET = 16;
static const int            F2_OFFSET = 12;
static const unsigned short RESET     = 1;
static const int            NEXT_7    = 4;
static const int            NONE      = 0;

static MicroInstruction withBS(BusSource bs) {
  return MicroInstruction((unsigned int) bs << BS_OFFSET);
}

static MicroInstruction withF2(SpecialFunction2 f2) {
  return MicroInstruction((unsigned int) f2 << F2_OFFSET);
}

static MicroInstruction withF1(SpecialFunction1 f1) {
  return MicroInstruction((unsigned int) f1 << F1_OFFSET);
}

TEST_CASE("OrbitFunctions names the Orbit task's functions with their codes of orbitmc.mu and the Orbit guide's figure 1-6") {
  CHECK((int) OrbitFunctions::ORBITDWC       == 014);
  CHECK((int) OrbitFunctions::ORBITDBCWID    == 015);
  CHECK((int) OrbitFunctions::ORBITDATA      == 016);
  CHECK((int) OrbitFunctions::ORBITSTATUS    == 017);
  CHECK((int) OrbitFunctions::ORBITDBCWIDSET == 010);
  CHECK((int) OrbitFunctions::ORBITXY        == 011);
  CHECK((int) OrbitFunctions::ORBITHEIGHT    == 012);
  CHECK((int) OrbitFunctions::ORBITFONT      == 013);
  CHECK((int) OrbitFunctions::ORBITINK       == 014);
  CHECK((int) OrbitFunctions::ORBITCONTROL   == 015);
  CHECK((int) OrbitFunctions::ORBITROSCMD    == 016);
}

TEST_CASE("OrbitFunctions emulates F1 14B to 17B, OrbitBlock (F1 3) and F2 10B to 16B, and refuses the rest of the Orbit task's functions: its bus sources, F1 10B to 13B, which only a RAM-related task has, and F2 17B (Orbit guide 1.9 and figure 1-6)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  OrbitFunctions  functions(&orbit);
  CHECK(functions.isEmulated(withF1(OrbitFunctions::ORBITDWC)));
  CHECK(functions.isEmulated(withF1(OrbitFunctions::ORBITSTATUS)));
  CHECK(functions.isEmulated(withF1(SpecialFunction1::BLOCK)));
  CHECK(functions.isEmulated(withF2(OrbitFunctions::ORBITDBCWIDSET)));
  CHECK(functions.isEmulated(withF2(OrbitFunctions::ORBITROSCMD)));
  CHECK(functions.isEmulated(withF1(SpecialFunction1::NONE)));
  CHECK_FALSE(functions.isEmulated(withBS(BusSource::TASK_SPECIFIC_3)));
  CHECK_FALSE(functions.isEmulated(withBS(BusSource::TASK_SPECIFIC_4)));
  CHECK_FALSE(functions.isEmulated(withF1(SpecialFunction1::TASK_SPECIFIC_10)));
  CHECK_FALSE(functions.isEmulated(withF1(SpecialFunction1::TASK_SPECIFIC_13)));
  CHECK_FALSE(functions.isEmulated(withF2(SpecialFunction2::TASK_SPECIFIC_17)));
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

TEST_CASE("OrbitFunctions puts OrbitDeltaWC (F1 14B), OrbitDBCWidthRead (F1 15B) and OrbitOutputData (F1 16B) on the BUS by AND, OrbitOutputData taking the word out of the output buffer (Orbit guide 1.5 and figure 1-6)") {
  const unsigned short minusHeight1 = 007777;
  const unsigned short dbc15Width1  = 0170000;
  const unsigned short lastBit      = 000001;
  const unsigned short oneWord      = 1;
  const unsigned short widthRunOut  = 0007777;
  const unsigned short incon        = 0100;
  const int            wordsOfFA0   = 010000;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  OrbitFunctions       functions(&orbit);
  orbit.control(RESET);
  orbit.height(minusHeight1);
  orbit.dbcWidthSet(dbc15Width1);
  orbit.fontData(lastBit);
  CHECK(functions.busAND(withF1(OrbitFunctions::ORBITDWC)) == oneWord);
  CHECK(functions.busAND(withF1(OrbitFunctions::ORBITDBCWID)) == widthRunOut);
  for (int word = 0; word < wordsOfFA0 - 1; word++) {
    functions.busAND(withF1(OrbitFunctions::ORBITDATA));
  }
  CHECK((orbit.status() & incon) == 0);
  functions.busAND(withF1(OrbitFunctions::ORBITDATA));
  CHECK((orbit.status() & incon) != 0);
}

TEST_CASE("OrbitFunctions gives the BUS to the Orbit with OrbitControl, OrbitXY, OrbitInk, OrbitHeight, OrbitDBCWidthSet and OrbitFontData, F2 15B, 11B, 14B, 12B, 10B and 13B: a one-bit character at x 0 and y 0 reads 100000B as the first word of the band (Orbit guide 1.5 and figure 1-6)") {
  const unsigned short x0y0         = 0;
  const unsigned short allOnes      = 0177777;
  const unsigned short minusHeight1 = 007777;
  const unsigned short dbc0Width1   = 0;
  const unsigned short sourceBit    = 0100000;
  const unsigned short incon        = 0100;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  OrbitFunctions       functions(&orbit);
  Registers            registers;
  functions.executeF2(withF2(OrbitFunctions::ORBITCONTROL), RESET, &registers);
  functions.executeF2(withF2(OrbitFunctions::ORBITXY), x0y0, &registers);
  functions.executeF2(withF2(OrbitFunctions::ORBITINK), allOnes, &registers);
  functions.executeF2(withF2(OrbitFunctions::ORBITHEIGHT), minusHeight1, &registers);
  functions.executeF2(withF2(OrbitFunctions::ORBITDBCWIDSET), dbc0Width1, &registers);
  CHECK(orbit.iacs());
  functions.executeF2(withF2(OrbitFunctions::ORBITFONT), sourceBit, &registers);
  CHECK_FALSE(orbit.iacs());
  while ((orbit.status() & incon) == 0) {
    orbit.outputData();
  }
  orbit.outputData();
  CHECK(orbit.outputData() == sourceBit);
}

TEST_CASE("OrbitFunctions' OrbitHeight, F2 12B, answers NEXT[7], modifier 4, while REFRESH is on, at the end of cycle 11765 after power-on, and 0 before (Orbit guide 1.9: 'OrbitHeight sets NEXT[7] if the refresh timer has expired')") {
  const long long      firstRefresh = 11765;
  const unsigned short minusHeight1 = 007777;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  OrbitFunctions       functions(&orbit);
  Registers            registers;
  orbit.reset();
  for (long long cycle = 1; cycle < firstRefresh; cycle++) {
    scheduler.cycle();
  }
  CHECK(functions.executeF2(withF2(OrbitFunctions::ORBITHEIGHT), minusHeight1, &registers) == NONE);
  scheduler.cycle();
  CHECK(functions.executeF2(withF2(OrbitFunctions::ORBITHEIGHT), minusHeight1, &registers) == NEXT_7);
}

TEST_CASE("OrbitFunctions' OrbitROSCommand, F2 16B, sends the BUS to the adapter as a ROS command (Orbit guide 1.3, 1.5 OrbitROSCommand)") {
  const unsigned short bitClock3002 = 025672;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  ROSAdapterFake       ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  OrbitFunctions       functions(&orbit);
  Registers            registers;
  functions.executeF2(withF2(OrbitFunctions::ORBITROSCMD), bitClock3002, &registers);
  CHECK(ros.commands() == std::vector<unsigned short>{bitClock3002});
}

TEST_CASE("OrbitFunctions' BLOCK, OrbitBlock (F1 3), clears RUN and with it the Orbit task's wakeup (Orbit guide 1.9 RUN)") {
  const unsigned short printers = 04;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  OrbitFunctions       functions(&orbit);
  orbit.startf(printers);
  functions.block();
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}
