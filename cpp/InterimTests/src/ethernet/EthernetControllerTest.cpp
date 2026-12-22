#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "display/MRTWakeupObserver.hpp"
#include "ethernet/EthernetController.hpp"
#include "fakes/EthernetTransceiverSpy.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotEntries.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"

#include <vector>


static const int HOST_ADDRESS         = 042;
static const int            FIFO_FULL_FOR_OUTPUT = 15;
static const int            WORD_CYCLES          = 32;
static const unsigned short CHECKSUM             = 0177777;

static int cyclesUntilWord(int word) {
  const int syncBitCycles = 2;
  return syncBitCycles + word * WORD_CYCLES;
}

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

TEST_CASE("EthernetController STARTF ORs BUS[14-15] into the I/O command flip flops ICMD and OCMD, which only EPFCT clears: a second SIO before the Ethernet task runs adds its command to the first's, and an SIO with neither bit leaves them and the wakeup as they are (Ethernet schematic 216323E sheet 7, 74109 at 35; ContrAlto 2 differs, replacing them)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startf(4);
  CHECK(controller.iocmd() == 0);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  controller.startf(1);
  controller.startf(2);
  CHECK(controller.iocmd() == 3);
  controller.startf(0100004);
  CHECK(controller.iocmd() == 3);
  controller.resetInterface();
  CHECK(controller.iocmd() == 0);
}

TEST_CASE("EthernetController's status, which EPFCT gates onto the BUS, reads the interface as it is: bits 13 and 14, low true, tell ICMD and OCMD, set by the SIOs since the last reset, so 371B after a reset command, 373B for input, 375B for output and 377B with no command; no data late, collision, bad CRC or incomplete packet without a network (manual 7.1, 7.3 EPFCT; Ethernet schematic 216323E sheet 16; EDP's reset test looks for 2771; ContrAlto 2 differs, always all ones)") {
  const unsigned short noCommand     = 0177777;
  const unsigned short resetCommand  = 0177771;
  const unsigned short inputCommand  = 0177773;
  const unsigned short outputCommand = 0177775;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  CHECK(controller.status() == noCommand);
  controller.startf(3);
  CHECK(controller.status() == resetCommand);
  controller.resetInterface();
  CHECK(controller.status() == noCommand);
  controller.startf(2);
  CHECK(controller.status() == inputCommand);
  controller.resetInterface();
  controller.startf(1);
  CHECK(controller.status() == outputCommand);
  CHECK_FALSE(controller.dataLate());
  CHECK_FALSE(controller.collision());
}

TEST_CASE("EthernetController's status clears bit 11, low true, while the collision flip flop the transceiver set is set, so EPFCT gates 357B onto the BUS for an output that collided, and all ones again once EPFCT has reset the interface (manual 7.1 status bit 11, 7.2 'sets the collision flip flop'; Ethernet schematic 216323E sheet 16)") {
  const unsigned short   collidedOutput = 0177755;
  const unsigned short   noCommand      = 0177777;
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startf(1);
  transceiver.detectCollision();
  CHECK(controller.status() == collidedOutput);
  controller.resetInterface();
  CHECK(controller.status() == noCommand);
}

TEST_CASE("EthernetController resetInterface (EPFCT) clears the I/O command, the busy and gone flip flops and the FIFO, so no operation is done, and removes the Ethernet task's wakeup (manual Ethernet microcode, ContrAlto 2)") {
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
  CHECK_FALSE(controller.operationDone());
  CHECK(controller.fifoEmpty());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetController's FIFO gives its words first in, first out: EILFCT looks at the first word, EIDFCT takes it") {
  const unsigned short first  = 0111111;
  const unsigned short second = 0122222;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  CHECK(controller.fifoEmpty());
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

TEST_CASE("EthernetController's phase encoder starts once 15 words are in the FIFO during an output and transmits one word every 32 microcycles, a bit being two system clock periods (manual 7.2: 2.94 megabits/sec, 5.44 microseconds a word)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT - 1; word++) {
    controller.writeOutputFIFO((unsigned short) (0100 + word));
  }
  run(scheduler, 2 * WORD_CYCLES);
  CHECK(transceiver.words().empty());
  const long long start = scheduler.cycles();
  controller.writeOutputFIFO(0100 + FIFO_FULL_FOR_OUTPUT - 1);
  run(scheduler, 2 * WORD_CYCLES);
  REQUIRE(transceiver.words().size() == 3);
  CHECK(transceiver.words() == std::vector<unsigned short>({0100, 0101, 0102}));
  CHECK(transceiver.cycles() == std::vector<long long>({start, start + WORD_CYCLES, start + 2 * WORD_CYCLES}));
}

TEST_CASE("EthernetController's output wakes the Ethernet task for a data word each time the encoder takes one from the full FIFO, once every 5.44 microseconds (manual 7.3; AltoIICode3.mu: EOSFCT 'Thereafter it will request a word every 5.44 us', EODFCT clears the wakeup when the buffer is nearly full)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  controller.writeOutputFIFO(0);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  run(scheduler, WORD_CYCLES - 1);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  scheduler.cycle();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  CHECK_FALSE(controller.operationDone());
}

TEST_CASE("EthernetController EEFCT starts the encoder on a FIFO not full and disables data wakeups: the words go out one every 32 microcycles, then the CRC word, uncomputed ones as in ContrAlto 2, and when it has gone the transmitter is done, OUTGONE, and the Ethernet task wakes (manual 7.2, 7.3 EEFCT; AltoIICode3.mu EODEND 'the interface will append the CRC and then generate an OUTGONE post wakeup')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  controller.writeOutputFIFO(0123);
  controller.writeOutputFIFO(0456);
  const long long start = scheduler.cycles();
  controller.endTransmission();
  run(scheduler, 3 * WORD_CYCLES - 1);
  CHECK(transceiver.words() == std::vector<unsigned short>({0123, 0456, CHECKSUM}));
  CHECK(transceiver.cycles() == std::vector<long long>({start, start + WORD_CYCLES, start + 2 * WORD_CYCLES}));
  CHECK(transceiver.ends() == 0);
  CHECK_FALSE(controller.operationDone());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  scheduler.cycle();
  CHECK(transceiver.ends() == 1);
  CHECK(transceiver.endCycle() == start + 3 * WORD_CYCLES);
  CHECK(controller.operationDone());
  CHECK(controller.fifoEmpty());
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController EEFCT, issued while the encoder sends a full FIFO, leaves it sending at its pace: the words left, then the CRC word, then OUTGONE, with no data wakeup between (manual 7.3 EEFCT 'disables further data wakeups')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  const long long start = scheduler.cycles();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  controller.writeOutputFIFO(FIFO_FULL_FOR_OUTPUT);
  controller.endTransmission();
  for (int word = 1; word <= FIFO_FULL_FOR_OUTPUT; word++) {
    run(scheduler, WORD_CYCLES);
    CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  }
  run(scheduler, 2 * WORD_CYCLES);
  REQUIRE(transceiver.words().size() == FIFO_FULL_FOR_OUTPUT + 2);
  CHECK(transceiver.words().back() == CHECKSUM);
  CHECK(transceiver.endCycle() == start + (FIFO_FULL_FOR_OUTPUT + 2) * WORD_CYCLES);
  CHECK(controller.operationDone());
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's encoder ends the packet when the FIFO runs dry, appending the CRC word, even before EEFCT (AltoIICode3.mu EODEND 'When the data buffer runs dry, the interface will append the CRC')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  run(scheduler, (FIFO_FULL_FOR_OUTPUT + 1) * WORD_CYCLES);
  REQUIRE(transceiver.words().size() == FIFO_FULL_FOR_OUTPUT + 1);
  CHECK(transceiver.words().back() == CHECKSUM);
  CHECK(transceiver.ends() == 1);
  CHECK(controller.operationDone());
}

TEST_CASE("EthernetController resetInterface (EPFCT) aborts the encoder's transmission: no more words go out (manual 7.3 reset command 'If the transmitter was on, it is stopped, even if it was in the middle of transmitting a packet')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  controller.writeOutputFIFO(0123);
  controller.writeOutputFIFO(0456);
  controller.endTransmission();
  controller.resetInterface();
  run(scheduler, 4 * WORD_CYCLES);
  CHECK(transceiver.words() == std::vector<unsigned short>({0123}));
  CHECK(transceiver.aborts() == 1);
  CHECK(transceiver.ends() == 0);
  CHECK_FALSE(controller.operationDone());
}

TEST_CASE("EthernetController's phase encoder does not start while its transceiver senses carrier: ready, with the FIFO full, it starts in the first cycle carrier is gone (manual 7.2 'The phase encoder will not start up while there is carrier present'; 7.3 EOSFCT 'wait for silence on the Ether')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  transceiver.setCarrier(true);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  run(scheduler, 10 * WORD_CYCLES);
  CHECK(transceiver.words().empty());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  transceiver.setCarrier(false);
  scheduler.cycle();
  REQUIRE(transceiver.words().size() == 1);
  CHECK(transceiver.cycles()[0] == scheduler.cycles());
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's output, filled to 16 words by the EODFCT that follows the TASK after the wakeup is cleared at 15, still starts the deferred encoder once the Ether is silent, and gets no data wakeup until the encoder has taken the FIFO below 15 words (AltoIICode3.mu EODMOR; EODFCT 'clears wakeup request if the buffer is now nearly full')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  transceiver.setCarrier(true);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT + 1; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  transceiver.setCarrier(false);
  scheduler.cycle();
  REQUIRE(transceiver.words().size() == 1);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  run(scheduler, WORD_CYCLES);
  CHECK(transceiver.words().size() == 2);
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's phase encoder, deferring to carrier, forgets the output EPFCT resets") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  transceiver.setCarrier(true);
  controller.startOutput();
  controller.writeOutputFIFO(0123);
  controller.endTransmission();
  run(scheduler, WORD_CYCLES);
  controller.resetInterface();
  transceiver.setCarrier(false);
  run(scheduler, 4 * WORD_CYCLES);
  CHECK(transceiver.words().empty());
  CHECK(transceiver.aborts() == 0);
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
  run(scheduler, 4 * WORD_CYCLES);
  CHECK_FALSE(controller.fifoEmpty());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetController resetInterface (EPFCT) stops the transmitter in the middle of a packet: the words already transmitted are not part of the next packet, as the FIFO only feeds the shift register to the cable (manual 7.2, 7.3; ContrAlto 2 differs, keeping its output index)") {
  const std::vector<unsigned short> words = {0001042, 0000602, 0123456};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO(0777);
  }
  run(scheduler, 2 * WORD_CYCLES);
  controller.resetInterface();
  controller.startOutput();
  for (unsigned short word : words) {
    controller.writeOutputFIFO(word);
  }
  controller.endTransmission();
  run(scheduler, (FIFO_FULL_FOR_OUTPUT + 2) * WORD_CYCLES);
  REQUIRE(hostInterface.sent().size() == 1);
  CHECK(hostInterface.sent()[0] == words);
}

TEST_CASE("EthernetController EISFCT starts the receiver hunting for a packet, which never comes without a network: input busy, no wakeup (ContrAlto 2)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startInput();
  CHECK_FALSE(controller.operationDone());
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  run(scheduler, 100000);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetController EISFCT only sets input busy, leaving the Ethernet task's wakeup as it is: an I/O command's POST still wakes the task (manual 7.3 EISFCT; Ethernet schematic 216323E sheets 12 and 13: the wakeup sources are levels, EISFCT sets only IBUSY; ContrAlto 2 differs, removing the wakeup)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  controller.reset();
  controller.startf(2);
  controller.startInput();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController clears only its countdown wakeup when the Ethernet task next runs: the task stays awake for the POST of an SIO's I/O command, or for two words received, which come while the countdown wakeup is set (manual 7.3 EWFCT; Ethernet schematic 216323E sheets 12 and 19: WAKEET = POST or DATA or COLL or OCDW, only OCDW cleared while the task is active; ContrAlto 2 differs, clearing every wakeup)") {
  const std::vector<unsigned short> words = {0042001, 0000602};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  MRTWakeupObserver*                mrt = controller.mrtWakeupObserver();
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.enableCountdownWakeup();
  mrt->mrtWakeup();
  controller.startf(3);
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  controller.resetInterface();
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(2));
  controller.enableCountdownWakeup();
  mrt->mrtWakeup();
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  controller.blockEther();
  controller.enableCountdownWakeup();
  mrt->mrtWakeup();
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's input keeps the Ethernet task awake for the POST of an SIO's I/O command when EIDFCT takes the FIFO below two words, which ends only the data wakeup (Ethernet schematic 216323E sheet 12: WAKEET = POST or DATA or COLL or OCDW)") {
  const std::vector<unsigned short> words = {0042001, 0000602, 0123456};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(2));
  controller.startf(1);
  controller.readInputFIFO();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's output keeps the Ethernet task awake for a collision when EODFCT fills the FIFO again, which ends only the data wakeup, so the microcode comes back to EBFCT and backs off (manual 7.2; Ethernet schematic 216323E sheet 12: WAKEET = POST or DATA or COLL or OCDW)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  transceiver.detectCollision();
  controller.writeOutputFIFO(0);
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController keeps the Ethernet task awake for a collision when EEFCT disables further data wakeups (manual 7.3 EEFCT; Ethernet schematic 216323E sheet 12: WAKEET = POST or DATA or COLL or OCDW)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  transceiver.detectCollision();
  controller.endTransmission();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's output keeps the Ethernet task awake for the POST of an SIO's I/O command when EODFCT fills the FIFO again, which ends only the data wakeup (Ethernet schematic 216323E sheet 12: WAKEET = POST or DATA or COLL or OCDW)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  controller.startf(1);
  controller.writeOutputFIFO(0);
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController keeps the Ethernet task awake for the POST of an SIO's I/O command when EEFCT disables further data wakeups (manual 7.3 EEFCT; Ethernet schematic 216323E sheet 12: WAKEET = POST or DATA or COLL or OCDW)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO((unsigned short) word);
  }
  controller.startf(1);
  controller.endTransmission();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController keeps the Ethernet task awake for a collision when the task's running clears the countdown wakeup (manual 7.3 EWFCT; Ethernet schematic 216323E sheet 12: WAKEET = POST or DATA or COLL or OCDW)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.enableCountdownWakeup();
  transceiver.detectCollision();
  controller.mrtWakeup();
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's countdown wakeup, set by EWFCT, wakes the Ethernet task at the next MRT wakeup it observes, once: the wakeup is cleared when the task next runs (manual 7.2, 7.3 EWFCT; AltoIICode3.mu EOCDWT, EOCDW1)") {
  Scheduler          scheduler;
  PriorityEncoder    wakeups;
  EthernetController controller(&scheduler, &wakeups, HOST_ADDRESS);
  MRTWakeupObserver* mrt = controller.mrtWakeupObserver();
  controller.reset();
  mrt->mrtWakeup();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  controller.enableCountdownWakeup();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  mrt->mrtWakeup();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  controller.etherRunning();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  mrt->mrtWakeup();
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
}

TEST_CASE("EthernetController sends the words of a packet, once the encoder has transmitted them and the CRC word, through the connected host interface") {
  const std::vector<unsigned short> words = {0001042, 0000602, 0123456};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startOutput();
  for (unsigned short word : words) {
    controller.writeOutputFIFO(word);
  }
  controller.endTransmission();
  run(scheduler, (3 + 1) * WORD_CYCLES - 1);
  CHECK(hostInterface.sent().empty());
  scheduler.cycle();
  REQUIRE(hostInterface.sent().size() == 1);
  CHECK(hostInterface.sent()[0] == words);
}

TEST_CASE("EthernetController sends a packet longer than the FIFO whole, the output refilling the FIFO a word each time the encoder takes one") {
  const int                   lastFIFOWords = 5;
  Scheduler                   scheduler;
  PriorityEncoder             wakeups;
  EthernetController          controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy      hostInterface;
  std::vector<unsigned short> words;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT + lastFIFOWords; word++) {
    words.push_back((unsigned short) (0100 + word));
  }
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    controller.writeOutputFIFO(words[(size_t) word]);
  }
  for (int word = FIFO_FULL_FOR_OUTPUT; word < FIFO_FULL_FOR_OUTPUT + lastFIFOWords; word++) {
    run(scheduler, WORD_CYCLES);
    controller.writeOutputFIFO(words[(size_t) word]);
  }
  controller.endTransmission();
  run(scheduler, (FIFO_FULL_FOR_OUTPUT + 2) * WORD_CYCLES);
  REQUIRE(hostInterface.sent().size() == 1);
  CHECK(hostInterface.sent()[0] == words);
}

TEST_CASE("EthernetController's receiver, once started (EISFCT), takes a packet arriving while it waits at the cable's pace: the first word is in the FIFO once the sync bit and its 16 bits have passed, 34 microcycles after carrier, the next one 32 microcycles later, when the Ethernet task wakes with two words in it (manual 7.2; audit E14, E15)") {
  const std::vector<unsigned short> words = {0042001, 0000602, 0123456};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(1) - 1);
  CHECK(controller.fifoEmpty());
  scheduler.cycle();
  CHECK(controller.lookInputFIFO() == words[0]);
  run(scheduler, WORD_CYCLES - 1);
  CHECK(wakeups.highestPriorityTask() == Task::EMULATOR);
  scheduler.cycle();
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's receiver takes the checksum word that ends a packet, all ones from a host interface, and ends the input once carrier has ended and the FIFO is read below two words: input busy clears and the Ethernet task wakes (ContrAlto 2)") {
  const std::vector<unsigned short> words            = {0042001, 0000602};
  const unsigned short              checksumWord     = 0177777;
  const int                         wordsAndChecksum = 3;
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(wordsAndChecksum));
  CHECK_FALSE(controller.operationDone());
  CHECK(controller.readInputFIFO() == words[0]);
  CHECK_FALSE(controller.operationDone());
  controller.blockEther();
  CHECK(controller.readInputFIFO() == words[1]);
  CHECK(controller.operationDone());
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  CHECK(controller.readInputFIFO() == checksumWord);
}

TEST_CASE("EthernetController's receiver holds 15 words in its FIFO and a 16th in its write latch; the next word, coming while the latch is still full, is lost and sets the input data late flip flop, which wakes the Ethernet task, ORs a one into NEXT[7] at EBFCT and clears status bit 10 until EPFCT (manual 7.2, 7.3 EBFCT, EPFCT; Ethernet schematic 216323E sheets 10, 12, 16, 22; AFIFO PROM enet.a49 full at 15; ContrAlto 2 differs, holding the words back)") {
  const int                   fifoWords       = 15;
  const int                   wordsToLateWord = 17;
  const unsigned short        dataLateStatus  = 0177737;
  const unsigned short        allOnes         = 0177777;
  Scheduler                   scheduler;
  PriorityEncoder             wakeups;
  EthernetController          controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy      hostInterface;
  std::vector<unsigned short> words;
  for (int word = 0; word < wordsToLateWord + 2; word++) {
    words.push_back((unsigned short) (0300 + word));
  }
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(wordsToLateWord - 1));
  CHECK_FALSE(controller.dataLate());
  controller.blockEther();
  run(scheduler, cyclesUntilWord(wordsToLateWord) - cyclesUntilWord(wordsToLateWord - 1));
  CHECK(controller.dataLate());
  CHECK(controller.status() == dataLateStatus);
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
  for (int word = 0; word <= fifoWords; word++) {
    CHECK(controller.readInputFIFO() == words[(size_t) word]);
  }
  controller.resetInterface();
  CHECK_FALSE(controller.dataLate());
  CHECK(controller.status() == allOnes);
}

TEST_CASE("EthernetController's empty FIFO, while the interface is busy, gives EILFCT and EIDFCT the word left in the RAM cell its read pointer is at, and EIDFCT moves the pointer on round the ring, leaving 15 words; once EPFCT resets the interface its pointers are held clear, at cell 0 (Ethernet schematic 216323E sheets 10, 11, 22: RDCNT = SYSCLK and EIDFCT, the counters cleared while neither IBUSY nor OBUSY; ContrAlto 2 differs, giving 0)") {
  const int                   fifoWords = 15;
  Scheduler                   scheduler;
  PriorityEncoder             wakeups;
  EthernetController          controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy      hostInterface;
  std::vector<unsigned short> words;
  for (int word = 0; word < fifoWords; word++) {
    words.push_back((unsigned short) (0400 + word));
  }
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(fifoWords + 1));
  for (int word = 0; word <= fifoWords; word++) {
    controller.readInputFIFO();
  }
  CHECK(controller.fifoEmpty());
  CHECK(controller.lookInputFIFO() == words[0]);
  CHECK(controller.readInputFIFO() == words[0]);
  CHECK_FALSE(controller.fifoEmpty());
  CHECK(controller.lookInputFIFO() == words[1]);
  controller.resetInterface();
  CHECK(controller.lookInputFIFO() == words[0]);
  CHECK(controller.readInputFIFO() == words[0]);
  CHECK(controller.fifoEmpty());
}

TEST_CASE("EthernetController's receiver, started again (EISFCT) after a packet with no EPFCT between, is not done until the FIFO is first read below two words, in the middle of the second packet, whose rest still arrives: the IN GONE of the first packet stays set but input busy hides it (characterization; Ethernet schematic 216323E sheets 12 to 14 differs: only EPFCT clears IBUSY and INGONE, so INGONE's POST would hold from the first packet on; AltoIICode3.mu issues EPFCT before every EISFCT)") {
  const std::vector<unsigned short> first            = {0042001, 0000602};
  const std::vector<unsigned short> second           = {0042002, 0000603, 0123456};
  const int                         wordsAndChecksum = 3;
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(first);
  run(scheduler, cyclesUntilWord(wordsAndChecksum));
  for (int word = 0; word < wordsAndChecksum; word++) {
    controller.readInputFIFO();
  }
  CHECK(controller.operationDone());
  controller.startInput();
  CHECK_FALSE(controller.operationDone());
  hostInterface.deliver(second);
  run(scheduler, cyclesUntilWord(2));
  CHECK_FALSE(controller.operationDone());
  CHECK(controller.readInputFIFO() == second[0]);
  CHECK(controller.operationDone());
  run(scheduler, 2 * WORD_CYCLES);
  CHECK(controller.readInputFIFO() == second[1]);
  CHECK(controller.readInputFIFO() == second[2]);
  CHECK(controller.readInputFIFO() == CHECKSUM);
  CHECK(controller.fifoEmpty());
}

TEST_CASE("EthernetController's empty FIFO, read (EIDFCT) after IN GONE and before EPFCT, still moves its read pointer on round the ring, leaving 15 words and the input done (characterization; Ethernet schematic 216323E sheets 10, 13, 14, 22: the counters are cleared only while neither IBUSY nor OBUSY, and only ERESET clears IBUSY and INGONE)") {
  const std::vector<unsigned short> words               = {0042001, 0000602};
  const int                         wordsAndChecksum    = 3;
  const int                         cellsToTheFirstWord = 13;
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(wordsAndChecksum));
  for (int word = 0; word < wordsAndChecksum; word++) {
    controller.readInputFIFO();
  }
  CHECK(controller.operationDone());
  CHECK(controller.fifoEmpty());
  controller.readInputFIFO();
  CHECK_FALSE(controller.fifoEmpty());
  CHECK(controller.operationDone());
  for (int cell = 1; cell < cellsToTheFirstWord; cell++) {
    controller.readInputFIFO();
  }
  CHECK(controller.lookInputFIFO() == words[0]);
  CHECK(controller.operationDone());
}

TEST_CASE("EthernetController's receiver, given a packet with no data words, goes done as soon as it puts the checksum word in the FIFO, IN GONE as at most one word is left, so the Ethernet task wakes for a POST and does not read the checksum word as the boot destination 377B (manual 7.2; Ethernet schematic 216323E sheet 14: INGONE J = BNE and ILOC; AltoIICode3.mu EIFRST, EIFBAD, EIFB00; ContrAlto 2 differs, keeping input busy)") {
  const std::vector<unsigned short> noWords;
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(noWords);
  run(scheduler, cyclesUntilWord(1));
  CHECK(controller.operationDone());
  CHECK(controller.post());
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}

TEST_CASE("EthernetController's receiver loses a packet that arrives while it is off: EISFCT starts it hunting for the beginning of the next packet, ignoring any packet passing before (manual 7.3, Ethernet microcode EISFCT; ContrAlto 2 differs, keeping it)") {
  const std::vector<unsigned short> words = {0042001, 0000602};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(10));
  controller.startInput();
  run(scheduler, cyclesUntilWord(2));
  CHECK(controller.fifoEmpty());
}

TEST_CASE("EthernetController's receiver takes only the first of two packets arriving while it waits: the second passes while it receives the first and is lost (manual 7.2, 7.3; ContrAlto 2 differs, keeping it)") {
  const std::vector<unsigned short> first            = {0042001, 0000602};
  const std::vector<unsigned short> second           = {0042001, 0000603};
  const int                         wordsAndChecksum = 3;
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  hostInterface.deliver(first);
  hostInterface.deliver(second);
  run(scheduler, cyclesUntilWord(wordsAndChecksum));
  for (int word = 0; word < wordsAndChecksum; word++) {
    controller.readInputFIFO();
  }
  controller.resetInterface();
  controller.startInput();
  run(scheduler, cyclesUntilWord(10));
  CHECK(controller.fifoEmpty());
}

TEST_CASE("EthernetController's receiver, reset (EPFCT) while it waits, loses a packet arriving before EISFCT starts it again (manual 7.3)") {
  const std::vector<unsigned short> words = {0042001, 0000602};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.startInput();
  controller.resetInterface();
  hostInterface.deliver(words);
  run(scheduler, WORD_CYCLES);
  controller.startInput();
  run(scheduler, cyclesUntilWord(10));
  CHECK(controller.fifoEmpty());
}

TEST_CASE("EthernetController hears only the transceiver connected last: a host interface connected before a transceiver no longer feeds the receiver, as an Alto has one transceiver cable (manual 7.2)") {
  const std::vector<unsigned short> words = {0042001, 0000602};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  EthernetTransceiverSpy            transceiver(&scheduler);
  controller.reset();
  controller.connectHostInterface(&hostInterface);
  controller.connectTransceiver(&transceiver);
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(2));
  CHECK(controller.fifoEmpty());
}

TEST_CASE("EthernetController hears only the host interface once it is connected after a transceiver: a collision on the cable left does not set its collision flip flop") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy hostInterface;
  EthernetTransceiverSpy transceiver(&scheduler);
  controller.reset();
  controller.connectTransceiver(&transceiver);
  controller.connectHostInterface(&hostInterface);
  transceiver.detectCollision();
  CHECK_FALSE(controller.collision());
}

TEST_CASE("EthernetController reset after a transceiver is connected still hears only that transceiver, not the host interface connected before it") {
  const std::vector<unsigned short> words = {0042001, 0000602};
  Scheduler                         scheduler;
  PriorityEncoder                   wakeups;
  EthernetController                controller(&scheduler, &wakeups, HOST_ADDRESS);
  PacketEncapsulationSpy            hostInterface;
  EthernetTransceiverSpy            transceiver(&scheduler);
  controller.connectHostInterface(&hostInterface);
  controller.connectTransceiver(&transceiver);
  controller.reset();
  controller.startInput();
  hostInterface.deliver(words);
  run(scheduler, cyclesUntilWord(2));
  CHECK(controller.fifoEmpty());
}

class EthernetRig {
public:
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  EthernetController     controller;
  PacketEncapsulationSpy hostInterface;

  explicit EthernetRig(bool hasHostInterface = true) :
  scheduler(),
  wakeups(),
  controller(&scheduler, &wakeups, HOST_ADDRESS),
  hostInterface()
  {
    controller.reset();
    if (hasHostInterface) {
      controller.connectHostInterface(&hostInterface);
    }
    controller.registerEvents();
  }

  void saveTo(SnapshotWriter* writer) const {
    scheduler.saveTo(writer);
    wakeups.saveTo(writer);
    controller.saveTo(writer);
  }

  void restoreFrom(SnapshotReader* reader) {
    scheduler.restoreFrom(reader);
    wakeups.restoreFrom(reader);
    controller.restoreFrom(reader);
  }
};

TEST_CASE("EthernetController restored from a snapshot in the middle of a transmission sends the packet the one saved sends: the words already transmitted, the FIFO going out and the transmission event waiting") {
  const int                   firstWords     = FIFO_FULL_FOR_OUTPUT + 2;
  const int                   cyclesUntilEnd = 3;
  const int                   wordsLeft      = firstWords + 1;
  EthernetRig                 saved;
  EthernetRig                 restored;
  std::vector<unsigned short> words;
  saved.controller.startOutput();
  for (int word = 0; word < firstWords; word++) {
    words.push_back((unsigned short) (0300 + word));
  }
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    saved.controller.writeOutputFIFO(words[(size_t) word]);
  }
  run(saved.scheduler, WORD_CYCLES);
  for (int word = FIFO_FULL_FOR_OUTPUT; word < firstWords; word++) {
    saved.controller.writeOutputFIFO(words[(size_t) word]);
  }
  run(saved.scheduler, cyclesUntilEnd);
  SnapshotCopy::copy(saved, &restored);
  run(saved.scheduler, WORD_CYCLES);
  run(restored.scheduler, WORD_CYCLES);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  restored.controller.endTransmission();
  run(restored.scheduler, wordsLeft * WORD_CYCLES);
  CHECK(saved.hostInterface.sent().empty());
  REQUIRE(restored.hostInterface.sent().size() == 1);
  CHECK(restored.hostInterface.sent()[0] == words);
  CHECK(restored.controller.operationDone());
}

TEST_CASE("EthernetController restored from a snapshot after its encoder transmitted the CRC word ends the packet without another, as the one saved does") {
  const std::vector<unsigned short> words         = {0300};
  const int                         afterChecksum = WORD_CYCLES + 1;
  EthernetRig                       saved;
  EthernetRig                       restored;
  saved.controller.startOutput();
  saved.controller.writeOutputFIFO(words[0]);
  saved.controller.endTransmission();
  run(saved.scheduler, afterChecksum);
  SnapshotCopy::copy(saved, &restored);
  run(saved.scheduler, WORD_CYCLES);
  run(restored.scheduler, WORD_CYCLES);
  REQUIRE(restored.hostInterface.sent().size() == 1);
  CHECK(restored.hostInterface.sent()[0] == words);
  CHECK(saved.hostInterface.sent() == restored.hostInterface.sent());
}

TEST_CASE("EthernetController restored from a snapshot while its encoder defers to a packet passing on the cable starts it as the one saved does, in the first cycle the packet's carrier is gone (manual 7.2 'The phase encoder will not start up while there is carrier present')") {
  const std::vector<unsigned short> passing     = {0042001, 0000602, 0123456};
  const int                         deferring   = WORD_CYCLES;
  const int                         transmitted = 5 * WORD_CYCLES;
  EthernetRig                       saved;
  EthernetRig                       restored;
  std::vector<unsigned short>       words;
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    words.push_back((unsigned short) (0300 + word));
  }
  saved.hostInterface.deliver(passing);
  saved.controller.startOutput();
  for (int word = 0; word < FIFO_FULL_FOR_OUTPUT; word++) {
    saved.controller.writeOutputFIFO(words[(size_t) word]);
  }
  saved.controller.endTransmission();
  run(saved.scheduler, deferring);
  SnapshotCopy::copy(saved, &restored);
  run(saved.scheduler, transmitted);
  run(restored.scheduler, transmitted);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  run(saved.scheduler, FIFO_FULL_FOR_OUTPUT * WORD_CYCLES);
  run(restored.scheduler, FIFO_FULL_FOR_OUTPUT * WORD_CYCLES);
  REQUIRE(restored.hostInterface.sent().size() == 1);
  CHECK(restored.hostInterface.sent()[0] == words);
  CHECK(saved.hostInterface.sent() == restored.hostInterface.sent());
}

TEST_CASE("EthernetController restored from a snapshot of an output that collided keeps the collision flip flop: EPFCT reads 357B until it resets the interface (manual 7.1 status bit 11)") {
  const unsigned short collidedOutput = 0177755;
  const unsigned short noCommand      = 0177777;
  EthernetRig          saved;
  EthernetRig          restored;
  saved.controller.startf(1);
  saved.controller.collisionDetected();
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.controller.collision());
  CHECK(restored.controller.status() == collidedOutput);
  restored.controller.resetInterface();
  CHECK(restored.controller.status() == noCommand);
}

TEST_CASE("EthernetController restored from a snapshot in the middle of a reception receives the rest of the packet the one saved receives: the packet, the next word and its arrival waiting, and the FIFO") {
  const std::vector<unsigned short> words            = {0042001, 0000602, 0123456, 0154321};
  const int                         wordsAndChecksum = 5;
  EthernetRig                       saved;
  EthernetRig                       restored;
  saved.controller.startInput();
  saved.hostInterface.deliver(words);
  run(saved.scheduler, cyclesUntilWord(2) + 1);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved.controller, restored.controller));
  run(saved.scheduler, cyclesUntilWord(wordsAndChecksum));
  run(restored.scheduler, cyclesUntilWord(wordsAndChecksum));
  for (size_t word = 0; word < words.size(); word++) {
    CHECK(restored.controller.readInputFIFO() == words[word]);
    CHECK(saved.controller.readInputFIFO() == words[word]);
  }
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("EthernetController with no host interface connected, restored from a snapshot in the middle of a reception, receives the rest of the packet the one saved receives") {
  const std::vector<unsigned short> words            = {0042001, 0000602, 0123456, 0154321};
  const int                         wordsAndChecksum = 5;
  const bool                        hasHostInterface = false;
  EthernetRig                       saved;
  EthernetRig                       restored(hasHostInterface);
  saved.controller.startInput();
  saved.hostInterface.deliver(words);
  run(saved.scheduler, cyclesUntilWord(2) + 1);
  SnapshotCopy::copy(saved, &restored);
  run(restored.scheduler, cyclesUntilWord(wordsAndChecksum));
  for (unsigned short word : words) {
    CHECK(restored.controller.readInputFIFO() == word);
  }
  CHECK(restored.controller.operationDone());
}

TEST_CASE("EthernetController restored from a snapshot of a receiver that lost a word hands out the words of the one saved, its FIFO's 15 and the one in its write latch, and keeps the input data late flip flop until EPFCT (manual 7.2, 7.3 EPFCT)") {
  const int                   fifoWords       = 15;
  const int                   wordsToLateWord = 17;
  const unsigned short        dataLateStatus  = 0177737;
  EthernetRig                 saved;
  EthernetRig                 restored;
  std::vector<unsigned short> words;
  for (int word = 0; word < wordsToLateWord; word++) {
    words.push_back((unsigned short) (0300 + word));
  }
  saved.controller.startInput();
  saved.hostInterface.deliver(words);
  run(saved.scheduler, cyclesUntilWord(wordsToLateWord));
  REQUIRE(saved.controller.dataLate());
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.controller.dataLate());
  CHECK(restored.controller.status() == dataLateStatus);
  for (int word = 0; word <= fifoWords; word++) {
    CHECK(restored.controller.readInputFIFO() == words[(size_t) word]);
    CHECK(saved.controller.readInputFIFO() == words[(size_t) word]);
  }
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  restored.controller.resetInterface();
  CHECK_FALSE(restored.controller.dataLate());
}

TEST_CASE("EthernetController restored from a snapshot drives the host address of the one saved for RSNF, as the Alto it restores answers to that address (manual 3.4, 7.1)") {
  const unsigned short bus = 0177523;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  EthernetController   saved(&scheduler, &wakeups, 0123);
  EthernetController   restored(&scheduler, &wakeups, HOST_ADDRESS);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.rsnf() == bus);
}

TEST_CASE("EthernetController saves how far its transmitter is as one state: 0 off, 1 deferring to carrier, 2 transmitting data, 3 transmitting the CRC word") {
  EthernetRig            rig;
  EthernetTransceiverSpy transceiver(&rig.scheduler);
  rig.controller.connectTransceiver(&transceiver);
  CHECK(SnapshotEntries::savedBy(rig.controller).at("outputState").number() == 0);
  transceiver.setCarrier(true);
  rig.controller.startOutput();
  rig.controller.writeOutputFIFO(0300);
  rig.controller.endTransmission();
  CHECK(SnapshotEntries::savedBy(rig.controller).at("outputState").number() == 1);
  transceiver.setCarrier(false);
  run(rig.scheduler, 2);
  CHECK(SnapshotEntries::savedBy(rig.controller).at("outputState").number() == 2);
  run(rig.scheduler, WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(rig.controller).at("outputState").number() == 3);
  run(rig.scheduler, WORD_CYCLES);
  CHECK(SnapshotEntries::savedBy(rig.controller).at("outputState").number() == 0);
}
