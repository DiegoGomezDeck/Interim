#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "fakes/ROSAdapterFake.hpp"
#include "microcode/Task.hpp"
#include "orbit/NoROSAdapter.hpp"
#include "orbit/OrbitController.hpp"


static const unsigned short RESET     = 1;
static const unsigned short WHICH     = 4;
static const unsigned short GOAWAY    = 010;
static const unsigned short SLOTTAKE  = 0100;
static const unsigned short ESS       = 0200;
static const int            AUX_SHIFT = 8;
static const unsigned short NIBBLE    = 017;
static const unsigned short PRINTERS  = 04;

static unsigned short auxControl(int value) {
  return (unsigned short) (value << AUX_SHIFT);
}

TEST_CASE("OrbitController after a RESET reports OrbitStatus 40B: stableROS on, and badROS, INCON, BEHIND and the ROS status nibble off, the values OrbitTest test 0 checks (Orbit guide 1.5 RESET and OrbitStatus; OrbitTest doc, test 0)") {
  const unsigned short stableROS = 0000040;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&wakeups, &ros);
  orbit.control(RESET);
  CHECK(orbit.status() == stableROS);
  CHECK_FALSE(orbit.iacs());
}

TEST_CASE("OrbitController's OrbitControl with ESS and SLOTTAKE (300B) gives the output to the adapter, and with ESS alone (200B) takes it back, as ESS enables changing SLOTTAKE (Orbit guide 1.5; ContrAlto 2 clears it only on RESET)") {
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&wakeups, &ros);
  orbit.control(ESS | SLOTTAKE);
  CHECK(orbit.slotTake());
  orbit.control(ESS);
  CHECK_FALSE(orbit.slotTake());
  orbit.control(SLOTTAKE);
  CHECK_FALSE(orbit.slotTake());
  orbit.control(ESS | SLOTTAKE);
  orbit.control(RESET);
  CHECK_FALSE(orbit.slotTake());
}

TEST_CASE("OrbitController's OrbitStatus shows in bits 12-15 the adapter status bits 4a to 4a+3 of the address a that OrbitControl last set with WHICH off (Orbit guide 1.5 WHICH and ROSStatus)") {
  const int       address = 5;
  const int       fa      = 7;
  PriorityEncoder wakeups;
  ROSAdapterFake  ros;
  OrbitController orbit(&wakeups, &ros);
  orbit.control(auxControl(address));
  CHECK((orbit.status() & NIBBLE) == address);
  orbit.control(auxControl(fa) | WHICH);
  CHECK((orbit.status() & NIBBLE) == address);
}

TEST_CASE("OrbitController's STARTF with SIO bit 13 (4) sets RUN and wakes the Orbit task, and OrbitBlock clears RUN and the wakeup (Orbit guide 1.9 Wakeups; manual appendix C SIO)") {
  const unsigned short printers       = 04;
  const unsigned short printersAndOne = 05;
  const unsigned short bit15          = 01;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&wakeups, &ros);
  orbit.startf(printers);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
  orbit.block();
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
  orbit.startf(printersAndOne);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
  orbit.block();
  orbit.startf(bit15);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController with setGOAWAY (10B) stops waking the Orbit task until a STARTF clears GOAWAY, as orbitmc.mu's ORREF says a StartIO hastens the wakeup (Orbit guide 1.9; orbitmc.mu ORREF)") {
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.control(GOAWAY);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
  orbit.startf(PRINTERS);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's STARTF clears IACS, which OrbitDBCWidthSet set (Orbit guide 1.9 IACS; 1.5 OrbitDBCWidthSet: 'IACS is cleared by StartIO(4)')") {
  const unsigned short dbcWidth = 0;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&wakeups, &ros);
  orbit.dbcWidthSet(dbcWidth);
  CHECK(orbit.iacs());
  orbit.startf(PRINTERS);
  CHECK_FALSE(orbit.iacs());
}

TEST_CASE("OrbitController's boot, the Alto's reset, clears RUN and the Orbit task's wakeup (Orbit guide 1.9: 'Whenever the Alto is reset (bootstrapped), the RUN condition is turned off')") {
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.boot();
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's RESET clears IACS and GOAWAY, so that the Orbit task wakes again while RUN is on (Orbit guide 1.9: IACS 'also cleared by ... reseting Orbit', GOAWAY 'cleared by a buffer switch or by an Orbit reset')") {
  const unsigned short dbcWidth = 0;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.dbcWidthSet(dbcWidth);
  orbit.control(GOAWAY);
  orbit.control(RESET);
  CHECK_FALSE(orbit.iacs());
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}
