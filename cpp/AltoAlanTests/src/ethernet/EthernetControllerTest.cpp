#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"
#include "ethernet/EthernetController.hpp"
#include "timing/Scheduler.hpp"


static const int HOST_ADDRESS        = 042;
static const int TRANSMISSION_CYCLES = 513;

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

TEST_CASE("EthernetController drives its host address, wired on the backplane, onto BUS[8-15] for RSNF, leaving BUS[0-7] ones (manual 3.4)") {
  const unsigned short bus = 0177442;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  CHECK(controller.rsnf() == bus);
}

TEST_CASE("EthernetController STARTF loads the I/O command flip flops ICMD and OCMD from BUS[14-15] and wakes the Ethernet task (manual 3.4, Ethernet microcode)") {
  const unsigned short bus = 0000003;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  CHECK(controller.iocmd() == 0);
  controller.startf(bus);
  CHECK(controller.iocmd() == 3);
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's status reads all ones without a network: no data late, collision, bad CRC or incomplete packet, and the IOCMD bits as ones (ContrAlto 2)") {
  const unsigned short allOnes = 0177777;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  CHECK(controller.status() == allOnes);
  CHECK_FALSE(controller.dataLate());
  CHECK_FALSE(controller.collision());
}

TEST_CASE("EthernetController resetInterface (EPFCT) clears the I/O command, the busy flip flops and the FIFO, and removes the Ethernet task's wakeup (manual Ethernet microcode, ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startf(2);
  controller.startOutput();
  controller.writeOutputFIFO(0123);
  CHECK_FALSE(controller.operationDone());
  controller.resetInterface();
  CHECK(controller.iocmd() == 0);
  CHECK(controller.operationDone());
  CHECK(controller.fifoEmpty());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetController's FIFO gives its words first in, first out: EILFCT looks at the first word, EIDFCT takes it; an empty FIFO gives 0 (ContrAlto 2)") {
  const unsigned short first  = 0111111;
  const unsigned short second = 0122222;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  CHECK(controller.fifoEmpty());
  CHECK(controller.lookInputFIFO() == 0);
  CHECK(controller.readInputFIFO() == 0);
  controller.writeOutputFIFO(first);
  controller.writeOutputFIFO(second);
  CHECK_FALSE(controller.fifoEmpty());
  CHECK(controller.lookInputFIFO() == first);
  CHECK(controller.readInputFIFO() == first);
  CHECK(controller.readInputFIFO() == second);
  CHECK(controller.fifoEmpty());
}

TEST_CASE("EthernetController's FIFO holds 16 words: a 17th write loses the first word (ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  for (int word = 0; word < 17; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  CHECK(controller.readInputFIFO() == 1);
}

TEST_CASE("EthernetController's output FIFO, once 15 words are in it during an output, removes the Ethernet task's wakeup and sends them in 87075 ns, then wakes the task for more (ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startOutput();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  for (int word = 0; word < 15; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  run(scheduler, TRANSMISSION_CYCLES - 1);
  CHECK_FALSE(controller.fifoEmpty());
  scheduler.cycle();
  CHECK(controller.fifoEmpty());
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  CHECK_FALSE(controller.operationDone());
}

TEST_CASE("EthernetController EEFCT ends the transmission: no wakeup until the last words are sent, 87075 ns later, when the output is done and the Ethernet task wakes (ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startOutput();
  controller.writeOutputFIFO(0123);
  controller.endTransmission();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  run(scheduler, TRANSMISSION_CYCLES - 1);
  CHECK_FALSE(controller.operationDone());
  scheduler.cycle();
  CHECK(controller.operationDone());
  CHECK(controller.fifoEmpty());
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController abandons a transmission the interface was reset during (ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startOutput();
  controller.writeOutputFIFO(0123);
  controller.endTransmission();
  controller.resetInterface();
  controller.writeOutputFIFO(0456);
  run(scheduler, TRANSMISSION_CYCLES);
  CHECK_FALSE(controller.fifoEmpty());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetController EISFCT starts the receiver hunting for a packet, which never comes without a network: input busy, no wakeup (ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startf(1);
  controller.startInput();
  CHECK_FALSE(controller.operationDone());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  run(scheduler, 100000);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetController's countdown wakeup, set by EWFCT, is cleared with the Ethernet task's wakeup when the task next runs (ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startf(1);
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  controller.enableCountdownWakeup();
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  controller.startf(1);
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}
