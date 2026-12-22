#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "ethernet/EthernetController.hpp"
#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetHubPort.hpp"
#include "fakes/EthernetTransceiverObserverSpy.hpp"
#include "timing/Scheduler.hpp"

#include <memory>
#include <stdexcept>
#include <vector>


static const int            PROPAGATION_CYCLES = 1;
static const int            BIT_CYCLES         = 2;
static const int            WORD_CYCLES        = 32;
static const int            FIRST_WORD_CYCLES  = BIT_CYCLES + WORD_CYCLES;
static const unsigned short CHECKSUM           = 0177777;

static void run(EthernetHub& hub, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    hub.cycle();
  }
}

static void transmitEveryWordTime(EthernetHub& hub, EthernetHubPort& port, const std::vector<unsigned short>& words) {
  for (unsigned short word : words) {
    port.transmit(word);
    run(hub, WORD_CYCLES);
  }
  port.endTransmission();
}

TEST_CASE("EthernetHub carries the words a port transmits to the observers of the other ports at the cable's pace: carrier when the leading edge of the sync bit has crossed the cable, a propagation cycle after the first word starts, each word once its 16 bits have followed the sync bit, and carrier ends with the last word's last bit (manual 7.0, 7.2)") {
  const std::vector<unsigned short> words = {0000042, 0000602, CHECKSUM};
  EthernetHub                       hub;
  EthernetHubPort                   sender(&hub);
  EthernetHubPort                   first(&hub);
  EthernetHubPort                   second(&hub);
  EthernetTransceiverObserverSpy    firstObserver(&hub);
  EthernetTransceiverObserverSpy    secondObserver(&hub);
  hub.plug(&sender);
  hub.plug(&first);
  hub.plug(&second);
  first.attach(&firstObserver);
  second.attach(&secondObserver);
  run(hub, 5);
  const long long start = hub.cycles();
  transmitEveryWordTime(hub, sender, words);
  run(hub, FIRST_WORD_CYCLES);
  const long long firstWord = start + PROPAGATION_CYCLES + FIRST_WORD_CYCLES;
  for (const EthernetTransceiverObserverSpy* observer : {&firstObserver, &secondObserver}) {
    CHECK(observer->carrierStarts() == std::vector<long long>({start + PROPAGATION_CYCLES}));
    CHECK(observer->words() == words);
    CHECK(observer->wordCycles() == std::vector<long long>({firstWord, firstWord + WORD_CYCLES, firstWord + 2 * WORD_CYCLES}));
    CHECK(observer->carrierEnds() == std::vector<long long>({firstWord + 2 * WORD_CYCLES}));
  }
}

TEST_CASE("EthernetHub is busy from the transmission of a port until the last bit of its last word has crossed the cable") {
  EthernetHub     hub;
  EthernetHubPort sender(&hub);
  EthernetHubPort receiver(&hub);
  hub.plug(&sender);
  hub.plug(&receiver);
  run(hub, 5);
  CHECK_FALSE(hub.isBusy());
  sender.transmit(CHECKSUM);
  CHECK(hub.isBusy());
  run(hub, FIRST_WORD_CYCLES);
  sender.endTransmission();
  run(hub, PROPAGATION_CYCLES + BIT_CYCLES - 1);
  CHECK(hub.isBusy());
  hub.cycle();
  CHECK_FALSE(hub.isBusy());
}

TEST_CASE("EthernetHub does not carry a transmission back to the port that sent it: an Alto does not receive its own packet, as ContrAlto 2 drops the UDP datagrams it sent") {
  EthernetHub                    hub;
  EthernetHubPort                sender(&hub);
  EthernetHubPort                other(&hub);
  EthernetTransceiverObserverSpy senderObserver(&hub);
  hub.plug(&sender);
  hub.plug(&other);
  sender.attach(&senderObserver);
  transmitEveryWordTime(hub, sender, {0000042, CHECKSUM});
  run(hub, FIRST_WORD_CYCLES);
  CHECK(senderObserver.carrierStarts().empty());
  CHECK(senderObserver.words().empty());
  CHECK(senderObserver.carrierEnds().empty());
}

TEST_CASE("EthernetHubPort with no observer attached drops the collision the hub detects in its transmission") {
  EthernetHub                    hub;
  EthernetHubPort                unobserved(&hub);
  EthernetHubPort                other(&hub);
  EthernetTransceiverObserverSpy observer(&hub);
  hub.plug(&unobserved);
  hub.plug(&other);
  other.attach(&observer);
  unobserved.transmit(0000042);
  other.transmit(0000043);
  run(hub, WORD_CYCLES);
  CHECK(observer.collisions().size() == 1);
}

TEST_CASE("EthernetHub takes up to 256 ports, the stations an Ethernet connects (manual 7.0)") {
  const int                                     maxPorts = 256;
  EthernetHub                                   hub;
  std::vector<std::unique_ptr<EthernetHubPort>> ports;
  for (int port = 0; port <= maxPorts; port++) {
    ports.push_back(std::make_unique<EthernetHubPort>(&hub));
  }
  for (int port = 0; port < maxPorts; port++) {
    hub.plug(ports[(size_t) port].get());
  }
  CHECK_THROWS_AS(hub.plug(ports.back().get()), std::logic_error);
}

TEST_CASE("EthernetHubPort senses carrier while another port's transmission is on the cable, from a propagation cycle after it starts until its last bit has passed, a bit after it ends, and never its own transmission (manual 7.2: carrier, the envelope of a passing packet)") {
  EthernetHub     hub;
  EthernetHubPort sender(&hub);
  EthernetHubPort other(&hub);
  hub.plug(&sender);
  hub.plug(&other);
  sender.transmit(0000042);
  CHECK_FALSE(other.carrier());
  hub.cycle();
  CHECK(other.carrier());
  CHECK_FALSE(sender.carrier());
  run(hub, WORD_CYCLES - 1);
  sender.transmit(CHECKSUM);
  run(hub, WORD_CYCLES);
  sender.endTransmission();
  run(hub, PROPAGATION_CYCLES + BIT_CYCLES - 1);
  CHECK(other.carrier());
  hub.cycle();
  CHECK_FALSE(other.carrier());
}

TEST_CASE("EthernetHub ends the carrier of an aborted transmission a bit after the abort, and the word it was sending never arrives (manual 7.3 reset command: an interrupted packet is an incomplete transmission to its receivers)") {
  EthernetHub                    hub;
  EthernetHubPort                sender(&hub);
  EthernetHubPort                other(&hub);
  EthernetTransceiverObserverSpy observer(&hub);
  hub.plug(&sender);
  hub.plug(&other);
  other.attach(&observer);
  sender.transmit(0000042);
  run(hub, 10);
  const long long abort = hub.cycles();
  sender.abortTransmission();
  run(hub, 2 * FIRST_WORD_CYCLES);
  CHECK(observer.carrierStarts().size() == 1);
  CHECK(observer.words().empty());
  CHECK(observer.carrierEnds() == std::vector<long long>({abort + PROPAGATION_CYCLES + BIT_CYCLES}));
}

TEST_CASE("EthernetHub, advanced a cycle after each EthernetController's cycle, carries the packet one controller sends into the input FIFO of another's started receiver while it is sent, the first word arriving before the sender's transmitter is done, then the checksum word") {
  const std::vector<unsigned short> words       = {0000042, 0000602, 0123456};
  const int                         hostAddress = 042;
  EthernetHub                       hub;
  EthernetHubPort                   senderPort(&hub);
  EthernetHubPort                   receiverPort(&hub);
  Scheduler                         senderScheduler;
  Scheduler                         receiverScheduler;
  PriorityEncoder                   senderWakeups;
  PriorityEncoder                   receiverWakeups;
  EthernetController                sender(&senderScheduler, &senderWakeups, hostAddress);
  EthernetController                receiver(&receiverScheduler, &receiverWakeups, hostAddress);
  bool                              receivedBeforeSenderDone = false;
  hub.plug(&senderPort);
  hub.plug(&receiverPort);
  sender.reset();
  receiver.reset();
  sender.connectTransceiver(&senderPort);
  receiver.connectTransceiver(&receiverPort);
  receiver.startInput();
  sender.startOutput();
  for (unsigned short word : words) {
    sender.writeOutputFIFO(word);
  }
  sender.endTransmission();
  for (int cycle = 0; cycle < 1000; cycle++) {
    senderScheduler.cycle();
    receiverScheduler.cycle();
    hub.cycle();
    if (!receiver.fifoEmpty() && !sender.operationDone()) {
      receivedBeforeSenderDone = true;
    }
  }
  CHECK(receivedBeforeSenderDone);
  for (unsigned short word : words) {
    CHECK(receiver.readInputFIFO() == word);
  }
  CHECK(receiver.readInputFIFO() == CHECKSUM);
  CHECK(receiver.operationDone());
}

TEST_CASE("EthernetHub tells two ports that start transmitting in the same cycle, too close to sense each other's carrier, of the collision, once each, when the other's leading edge reaches them; the other ports hear nothing of the garbled packets but sense carrier until both have stopped, and hear the next packet whole (manual 7.2: 'collisions can only happen because of delay in sensing carrier'; collisions 'detected at the transceiver')") {
  EthernetHub                    hub;
  EthernetHubPort                first(&hub);
  EthernetHubPort                second(&hub);
  EthernetHubPort                listener(&hub);
  EthernetTransceiverObserverSpy firstObserver(&hub);
  EthernetTransceiverObserverSpy secondObserver(&hub);
  EthernetTransceiverObserverSpy listenerObserver(&hub);
  hub.plug(&first);
  hub.plug(&second);
  hub.plug(&listener);
  first.attach(&firstObserver);
  second.attach(&secondObserver);
  listener.attach(&listenerObserver);
  const long long start = hub.cycles();
  first.transmit(0000042);
  second.transmit(0000043);
  run(hub, 2 * WORD_CYCLES);
  CHECK(firstObserver.collisions() == std::vector<long long>({start + PROPAGATION_CYCLES}));
  CHECK(secondObserver.collisions() == std::vector<long long>({start + PROPAGATION_CYCLES}));
  CHECK(listener.carrier());
  first.abortTransmission();
  run(hub, WORD_CYCLES);
  CHECK(listener.carrier());
  second.abortTransmission();
  run(hub, PROPAGATION_CYCLES + BIT_CYCLES);
  CHECK_FALSE(listener.carrier());
  CHECK(listenerObserver.carrierStarts().empty());
  CHECK(listenerObserver.words().empty());
  CHECK(listenerObserver.carrierEnds().empty());
  transmitEveryWordTime(hub, first, {0000044, CHECKSUM});
  run(hub, FIRST_WORD_CYCLES);
  CHECK(listenerObserver.words() == std::vector<unsigned short>({0000044, CHECKSUM}));
  CHECK(firstObserver.collisions().size() == 1);
}
