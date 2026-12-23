#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "ethernet/EthernetController.hpp"
#include "ethernet/EthernetFunctions.hpp"
#include "fakes/AnswersOf.hpp"
#include "fakes/EthernetTransceiverSpy.hpp"
#include "fakes/MicroWords.hpp"
#include "microcode/Task.hpp"
#include "timing/Scheduler.hpp"


static const int HOST_ADDRESS = 042;

static MicroInstruction withBS(BusSource bs) {
  return MicroInstruction(MicroWords::bs(bs));
}

static MicroInstruction withF1(SpecialFunction1 f1) {
  return MicroInstruction(MicroWords::f1(f1));
}

static MicroInstruction withF2(SpecialFunction2 f2) {
  return MicroInstruction(MicroWords::f2(f2));
}

TEST_CASE("EthernetFunctions names the Ethernet task's task-specific functions with their codes of the Alto II Ethernet microcode") {
  CHECK((int) EthernetFunctions::EIDFCT == 4);
  CHECK((int) EthernetFunctions::EILFCT == 013);
  CHECK((int) EthernetFunctions::EPFCT  == 014);
  CHECK((int) EthernetFunctions::EWFCT  == 015);
  CHECK((int) EthernetFunctions::EODFCT == 010);
  CHECK((int) EthernetFunctions::EOSFCT == 011);
  CHECK((int) EthernetFunctions::ERBFCT == 012);
  CHECK((int) EthernetFunctions::EEFCT  == 013);
  CHECK((int) EthernetFunctions::EBFCT  == 014);
  CHECK((int) EthernetFunctions::ECBFCT == 015);
  CHECK((int) EthernetFunctions::EISFCT == 016);
}

TEST_CASE("EthernetFunctions executes the undefined Ethernet F1 10B to 12B, 16B and 17B and F2 17B with no effect, as the board leaves them undecoded, and refuses BS 3 (Ethernet schematic 216323E sheet 6)") {
  const unsigned short   word           = 0123456;
  const SpecialFunction1 undefinedF1[5] = {SpecialFunction1::TASK_SPECIFIC_10, SpecialFunction1::TASK_SPECIFIC_11, SpecialFunction1::TASK_SPECIFIC_12, SpecialFunction1::TASK_SPECIFIC_16, SpecialFunction1::TASK_SPECIFIC_17};
  const SpecialFunction2 undefinedF2    = SpecialFunction2::TASK_SPECIFIC_17;
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions      functions(&controller);
  Registers              registers;
  controller.reset();
  functions.executeF2(withF2(EthernetFunctions::EODFCT), word, &registers);
  const unsigned short status = controller.status();
  for (const SpecialFunction1 f1 : undefinedF1) {
    CHECK(functions.isEmulated(withF1(f1)));
    CHECK(AnswersOf::task(&functions, withF1(f1)).busAND() == 0177777);
    functions.executeF1(f1, 0177777);
  }
  CHECK(functions.isEmulated(withF2(undefinedF2)));
  CHECK(functions.executeF2(withF2(undefinedF2), 0177777, &registers) == 0);
  CHECK(controller.status() == status);
  CHECK(controller.iocmd() == 0);
  CHECK(controller.lookInputFIFO() == word);
  CHECK_FALSE(controller.post());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  CHECK_FALSE(functions.isEmulated(withBS(BusSource::TASK_SPECIFIC_3)));
  CHECK(functions.isEmulated(withBS(EthernetFunctions::EIDFCT)));
}

TEST_CASE("EthernetFunctions EIDFCT puts the FIFO's first word on the BUS and takes it; EILFCT gates the first word onto the BUS without taking it") {
  const unsigned short first   = 0111111;
  const unsigned short second  = 0122222;
  const unsigned short allOnes = 0177777;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions    functions(&controller);
  Registers            registers;
  controller.reset();
  controller.writeOutputFIFO(first);
  controller.writeOutputFIFO(second);
  CHECK(AnswersOf::task(&functions, withF1(EthernetFunctions::EILFCT)).busAND() == first);
  CHECK(AnswersOf::task(&functions, withF1(SpecialFunction1::NONE)).busAND() == allOnes);
  CHECK(functions.executeBS(withBS(EthernetFunctions::EIDFCT), &registers) == first);
  CHECK(AnswersOf::task(&functions, withF1(EthernetFunctions::EILFCT)).busAND() == second);
}

TEST_CASE("EthernetFunctions EPFCT gates the interface status as it is before the reset onto the BUS, 371B after a reset command, then resets the interface (manual 7.3 EPFCT; AltoIICode3.mu ERBRES, EPOST)") {
  const unsigned short status = 0177771;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions    functions(&controller);
  controller.reset();
  controller.startf(3);
  CHECK(AnswersOf::task(&functions, withF1(EthernetFunctions::EPFCT)).busAND() == status);
  functions.executeF1(EthernetFunctions::EPFCT, status);
  CHECK(controller.iocmd() == 0);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetFunctions EWFCT sets the countdown wakeup, which wakes the Ethernet task at the next MRT wakeup and is cleared, with the task's wakeup when nothing else holds it, when the Ethernet task next executes") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions  functions(&controller);
  controller.reset();
  functions.executeF1(EthernetFunctions::EWFCT, 0);
  controller.mrtWakeupObserver()->mrtWakeup();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  functions.executing();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetFunctions EODFCT loads the FIFO from the BUS, EOSFCT starts the output, EEFCT ends it") {
  const unsigned short word = 0123456;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions    functions(&controller);
  Registers            registers;
  controller.reset();
  CHECK(functions.executeF2(withF2(EthernetFunctions::EOSFCT), 0, &registers) == 0);
  CHECK_FALSE(controller.operationDone());
  CHECK(functions.executeF2(withF2(EthernetFunctions::EODFCT), word, &registers) == 0);
  CHECK(controller.lookInputFIFO() == word);
  CHECK(functions.executeF2(withF2(EthernetFunctions::EEFCT), 0, &registers) == 0);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetFunctions ERBFCT ORs the I/O command ICMD, OCMD into NEXT[6-7]") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions  functions(&controller);
  Registers          registers;
  controller.reset();
  controller.startf(3);
  CHECK(functions.executeF2(withF2(EthernetFunctions::ERBFCT), 0, &registers) == 014);
  functions.executeF1(EthernetFunctions::EPFCT, 0);
  controller.startf(1);
  CHECK(functions.executeF2(withF2(EthernetFunctions::ERBFCT), 0, &registers) == 004);
}

TEST_CASE("EthernetFunctions EBFCT ORs a one into NEXT[7] for an I/O command, none after a reset, and NEXT[6] would show a collision; ECBFCT ORs a one into NEXT[7] while the FIFO is not empty") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions  functions(&controller);
  Registers          registers;
  controller.reset();
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 0);
  controller.startOutput();
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 0);
  controller.startf(2);
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 4);
  CHECK(functions.executeF2(withF2(EthernetFunctions::ECBFCT), 0, &registers) == 0);
  controller.writeOutputFIFO(1);
  CHECK(functions.executeF2(withF2(EthernetFunctions::ECBFCT), 0, &registers) == 4);
}

TEST_CASE("EthernetFunctions EBFCT ORs no one into NEXT[7] after EPFCT with nothing pending, as NEXT7 = IDL % OCMD % ICMD % OUTGONE % INGONE, so the output countdown wait loop EOCDWT counts down (AltoIICode3.mu EBFCT, EORST2, EOCDWT)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions  functions(&controller);
  Registers          registers;
  controller.reset();
  controller.startf(1);
  functions.executeF2(withF2(EthernetFunctions::EOSFCT), 0, &registers);
  functions.executeF1(EthernetFunctions::EPFCT, 0);
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 0);
}

TEST_CASE("EthernetFunctions EBFCT ORs a one into NEXT[7] once the transmitter goes done, OUTGONE, until EPFCT resets the interface (manual 7.3 EBFCT, AltoIICode3.mu EOEOT)") {
  const int          transmissionCycles = 513;
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions  functions(&controller);
  Registers          registers;
  controller.reset();
  functions.executeF2(withF2(EthernetFunctions::EOSFCT), 0, &registers);
  functions.executeF2(withF2(EthernetFunctions::EODFCT), 0123, &registers);
  functions.executeF2(withF2(EthernetFunctions::EEFCT), 0, &registers);
  for (int cycle = 0; cycle < transmissionCycles; cycle++) {
    scheduler.cycle();
  }
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 4);
  functions.executeF1(EthernetFunctions::EPFCT, 0);
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 0);
}

TEST_CASE("EthernetFunctions EISFCT starts the receiver; BLOCK removes the Ethernet task's wakeup") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions  functions(&controller);
  Registers          registers;
  controller.reset();
  CHECK(functions.executeF2(withF2(EthernetFunctions::EISFCT), 0, &registers) == 0);
  CHECK_FALSE(controller.operationDone());
  controller.startf(1);
  functions.block();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetFunctions EBFCT ORs a one into NEXT[6], and none into NEXT[7], once the transceiver detects a collision during an output, which wakes the Ethernet task, until EPFCT resets the interface: the microcode goes to EODCOL or EOECOL, EPFCT and EOREST to back off (manual 7.2 'sets the collision flip flop causing a wakeup request to the microcode which resets the interface', 7.3 EBFCT; AltoIICode3.mu EODCOL, EOECOL)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetFunctions      functions(&controller);
  EthernetTransceiverSpy transceiver(&scheduler);
  Registers              registers;
  controller.reset();
  controller.connectTransceiver(&transceiver);
  functions.executeF2(withF2(EthernetFunctions::EOSFCT), 0, &registers);
  functions.executeF2(withF2(EthernetFunctions::EODFCT), 0123, &registers);
  functions.executeF2(withF2(EthernetFunctions::EEFCT), 0, &registers);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  transceiver.detectCollision();
  CHECK(controller.collision());
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 010);
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  functions.executeF1(EthernetFunctions::EPFCT, 0);
  CHECK_FALSE(controller.collision());
  CHECK(functions.executeF2(withF2(EthernetFunctions::EBFCT), 0, &registers) == 0);
  CHECK(transceiver.aborts() == 1);
}
