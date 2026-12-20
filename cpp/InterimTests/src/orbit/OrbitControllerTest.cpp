#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "fakes/ROSAdapterFake.hpp"
#include "microcode/Task.hpp"
#include "orbit/NoROSAdapter.hpp"
#include "orbit/OrbitController.hpp"
#include "timing/Scheduler.hpp"


static const unsigned short RESET     = 1;
static const unsigned short WHICH     = 4;
static const unsigned short CLRFRESH  = 2;
static const unsigned short GOAWAY    = 010;
static const unsigned short CLRBEHIND = 020;
static const unsigned short SLOTTAKE  = 0100;
static const unsigned short ESS       = 0200;
static const int            AUX_SHIFT = 8;
static const unsigned short NIBBLE    = 017;
static const unsigned short BEHIND    = 020;
static const unsigned short INCON     = 0100;
static const unsigned short PRINTERS  = 04;

static void run(Scheduler& scheduler, long long cycles) {
  for (long long cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

static int readsUntilSwitch(OrbitController& orbit) {
  const unsigned short incon = orbit.status() & INCON;
  int                  reads = 0;
  while ((orbit.status() & INCON) == incon) {
    orbit.outputData();
    reads++;
  }
  return reads;
}

static unsigned short auxControl(int value) {
  return (unsigned short) (value << AUX_SHIFT);
}

TEST_CASE("OrbitController after a RESET reports OrbitStatus 40B: stableROS on, and badROS, INCON, BEHIND and the ROS status nibble off, the values OrbitTest test 0 checks (Orbit guide 1.5 RESET and OrbitStatus; OrbitTest doc, test 0)") {
  const unsigned short stableROS = 0000040;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  CHECK(orbit.status() == stableROS);
  CHECK_FALSE(orbit.iacs());
}

TEST_CASE("OrbitController's OrbitControl with ESS and SLOTTAKE (300B) gives the output to the adapter, and with ESS alone (200B) takes it back, as ESS enables changing SLOTTAKE (Orbit guide 1.5; ContrAlto 2 clears it only on RESET)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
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
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  ROSAdapterFake  ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(auxControl(address));
  CHECK((orbit.status() & NIBBLE) == address);
  orbit.control(auxControl(fa) | WHICH);
  CHECK((orbit.status() & NIBBLE) == address);
}

TEST_CASE("OrbitController's STARTF with SIO bit 13 (4) sets RUN and wakes the Orbit task, and OrbitBlock clears RUN and the wakeup (Orbit guide 1.9 Wakeups; manual appendix C SIO)") {
  const unsigned short printers       = 04;
  const unsigned short printersAndOne = 05;
  const unsigned short bit15          = 01;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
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
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.control(GOAWAY);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
  orbit.startf(PRINTERS);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's STARTF clears IACS, which OrbitDBCWidthSet set (Orbit guide 1.9 IACS; 1.5 OrbitDBCWidthSet: 'IACS is cleared by StartIO(4)')") {
  const unsigned short dbcWidth = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.dbcWidthSet(dbcWidth);
  CHECK(orbit.iacs());
  orbit.startf(PRINTERS);
  CHECK_FALSE(orbit.iacs());
}

TEST_CASE("OrbitController's boot, the Alto's reset, clears RUN and the Orbit task's wakeup (Orbit guide 1.9: 'Whenever the Alto is reset (bootstrapped), the RUN condition is turned off')") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.boot();
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's RESET clears IACS and GOAWAY, so that the Orbit task wakes again while RUN is on (Orbit guide 1.9: IACS 'also cleared by ... reseting Orbit', GOAWAY 'cleared by a buffer switch or by an Orbit reset')") {
  const unsigned short dbcWidth = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.dbcWidthSet(dbcWidth);
  orbit.control(GOAWAY);
  orbit.control(RESET);
  CHECK_FALSE(orbit.iacs());
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController raises REFRESH 2 ms after power-on, at the end of cycle 11765, and every 2 ms after that, at the end of cycle 23530, RUN on or off, and CLRFRESH (2) clears it without moving the timer (Orbit guide 1.9: 'REFRESH Set every 2 ms. by a timer, Cleared by the CLRFRESH bit'; OrbitTest doc, test 1)") {
  const long long firstRefresh  = 11765;
  const long long secondRefresh = 23530;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.reset();
  run(scheduler, firstRefresh - 1);
  CHECK_FALSE(orbit.refresh());
  scheduler.cycle();
  CHECK(orbit.refresh());
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
  orbit.control(CLRFRESH);
  CHECK_FALSE(orbit.refresh());
  run(scheduler, secondRefresh - firstRefresh - 1);
  CHECK_FALSE(orbit.refresh());
  scheduler.cycle();
  CHECK(orbit.refresh());
}

TEST_CASE("OrbitController wakes the Orbit task on REFRESH even with GOAWAY set, while RUN is on (Orbit guide 1.9 wakeup condition: RUN and [REFRESH=1 or GOAWAY=0])") {
  const long long firstRefresh = 11765;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.reset();
  orbit.startf(PRINTERS);
  orbit.control(GOAWAY);
  run(scheduler, firstRefresh);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
  orbit.control(GOAWAY | CLRFRESH);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's OrbitOutputData reads (400B-FA)*16 = 4096 words with FA 0 before INCON changes, and BEHIND sets because GOAWAY was off, as OrbitTest test 4 checks (Orbit guide 1.2, 1.5 INCON and BEHIND; OrbitTest doc, test 4)") {
  const int       wordsOfFA0 = 010000;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  CHECK(readsUntilSwitch(orbit) == wordsOfFA0);
  CHECK((orbit.status() & BEHIND) != 0);
}

TEST_CASE("OrbitController's OrbitOutputData reads (400B-FA)*16 = 128 words with FA 370B between two buffer switches, once in sync, as OrbitTest test 4 parameter set 2 reads 200B words (Orbit guide 1.2, 1.8; OrbitTest doc, test 4; ContrAlto 2 oracle)") {
  const int       fa370     = 0370;
  const int       wordsOfFA = 0200;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.control(auxControl(fa370) | WHICH);
  readsUntilSwitch(orbit);
  CHECK(readsUntilSwitch(orbit) == wordsOfFA);
}

TEST_CASE("OrbitController examines FA only after the last 16 bits of a scan-line: FA 370B set after the first word still reads scan-line 0 whole, 400B words, and 10B words of each of the other 15, 570B in all (Orbit guide 1.8)") {
  const int       fa370       = 0370;
  const int       firstWord   = 1;
  const int       wordsToRead = 0570;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.outputData();
  orbit.control(auxControl(fa370) | WHICH);
  CHECK(firstWord + readsUntilSwitch(orbit) == wordsToRead);
}

TEST_CASE("OrbitController with GOAWAY set before the switch keeps BEHIND off, and the switch clears GOAWAY, waking the Orbit task again (Orbit guide 1.5 BEHIND, 1.9 GOAWAY: 'The buffer switch will turn off GOAWAY')") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.startf(PRINTERS);
  orbit.control(GOAWAY);
  readsUntilSwitch(orbit);
  CHECK((orbit.status() & BEHIND) == 0);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's OrbitControl with clrBEHIND (20B) clears BEHIND (Orbit guide 1.5 clrBEHIND)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  readsUntilSwitch(orbit);
  orbit.control(CLRBEHIND);
  CHECK((orbit.status() & BEHIND) == 0);
}

TEST_CASE("OrbitController's RESET sets FA to 0 and assigns buffer A to the image buffer: INCON 0, and 4096 words to read before the next switch (Orbit guide 1.5 RESET: 'FA_0, SLOTTAKE_0, band buffer A is assigned to the image buffer')") {
  const int       fa370      = 0370;
  const int       wordsOfFA0 = 010000;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(auxControl(fa370) | WHICH);
  readsUntilSwitch(orbit);
  orbit.outputData();
  orbit.control(RESET);
  CHECK((orbit.status() & INCON) == 0);
  CHECK(readsUntilSwitch(orbit) == wordsOfFA0);
}
