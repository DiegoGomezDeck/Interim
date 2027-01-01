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


static const int            PROPAGATION_CYCLES = 1000;
static const int            BIT_CYCLES         = 2;
static const int            WORD_CYCLES        = 32;
static const int            FIRST_WORD_CYCLES  = BIT_CYCLES + WORD_CYCLES;
static const unsigned short CHECKSUM           = 0177777;

class PluggedCable {
private:
  EthernetHub                   _hub;
  std::vector<EthernetHubPort*> _ports;

public:
  PluggedCable() :
    _hub(),
    _ports()
  {
  }

  EthernetHub* hub() {
    return &_hub;
  }

  void plug(EthernetHubPort* port) {
    _hub.plug(port);
    _ports.push_back(port);
  }

  void run(int cycles) {
    for (int cycle = 0; cycle < cycles; cycle++) {
      for (EthernetHubPort* port : _ports) {
        port->cycle();
      }
      _hub.endTurn(1);
    }
  }

  void transmitEveryWordTime(EthernetHubPort* sender, const std::vector<unsigned short>& words) {
    for (unsigned short word : words) {
      sender->transmit(word);
      run(WORD_CYCLES);
    }
    sender->endTransmission();
  }
};

TEST_CASE("EthernetHub carries the words a port transmits to the observers of the other ports at the cable's pace: carrier when the leading edge of the sync bit has crossed the cable, a propagation cycle after the first word starts, each word once its 16 bits have followed the sync bit, and carrier ends with the last word's last bit (manual 7.0, 7.2)") {
  const std::vector<unsigned short> words = {0000042, 0000602, CHECKSUM};
  PluggedCable                      cable;
  EthernetHubPort                   sender;
  EthernetHubPort                   first;
  EthernetHubPort                   second;
  EthernetTransceiverObserverSpy    firstObserver(&first);
  EthernetTransceiverObserverSpy    secondObserver(&second);
  cable.plug(&sender);
  cable.plug(&first);
  cable.plug(&second);
  first.attach(&firstObserver);
  second.attach(&secondObserver);
  cable.run(5);
  const long long start = cable.hub()->cycles();
  cable.transmitEveryWordTime(&sender, words);
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  const long long firstWord = start + PROPAGATION_CYCLES + FIRST_WORD_CYCLES;
  for (const EthernetTransceiverObserverSpy* observer : {&firstObserver, &secondObserver}) {
    CHECK(observer->carrierStarts() == std::vector<long long>({start + PROPAGATION_CYCLES}));
    CHECK(observer->words() == words);
    CHECK(observer->wordCycles() == std::vector<long long>({firstWord, firstWord + WORD_CYCLES, firstWord + 2 * WORD_CYCLES}));
    CHECK(observer->carrierEnds() == std::vector<long long>({firstWord + 2 * WORD_CYCLES}));
  }
}

TEST_CASE("EthernetHub is not silent from the transmission of a port until the last bit of its last word has crossed the cable") {
  PluggedCable    cable;
  EthernetHubPort sender;
  EthernetHubPort receiver;
  cable.plug(&sender);
  cable.plug(&receiver);
  cable.run(5);
  CHECK(cable.hub()->isSilent());
  sender.transmit(CHECKSUM);
  CHECK_FALSE(cable.hub()->isSilent());
  cable.run(FIRST_WORD_CYCLES);
  sender.endTransmission();
  cable.run(PROPAGATION_CYCLES + BIT_CYCLES - 1);
  CHECK_FALSE(cable.hub()->isSilent());
  cable.run(1);
  CHECK(cable.hub()->isSilent());
}

TEST_CASE("EthernetHub does not carry a transmission back to the port that sent it: an Alto does not receive its own packet, as ContrAlto 2 drops the UDP datagrams it sent") {
  PluggedCable                   cable;
  EthernetHubPort                sender;
  EthernetHubPort                other;
  EthernetTransceiverObserverSpy senderObserver(&sender);
  cable.plug(&sender);
  cable.plug(&other);
  sender.attach(&senderObserver);
  cable.transmitEveryWordTime(&sender, {0000042, CHECKSUM});
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  CHECK(senderObserver.carrierStarts().empty());
  CHECK(senderObserver.words().empty());
  CHECK(senderObserver.carrierEnds().empty());
}

TEST_CASE("EthernetHubPort with no observer attached drops the collision the hub detects in its transmission") {
  PluggedCable                   cable;
  EthernetHubPort                unobserved;
  EthernetHubPort                other;
  EthernetTransceiverObserverSpy observer(&other);
  cable.plug(&unobserved);
  cable.plug(&other);
  other.attach(&observer);
  unobserved.transmit(0000042);
  other.transmit(0000043);
  cable.run(PROPAGATION_CYCLES + WORD_CYCLES);
  CHECK(observer.collisions().size() == 1);
}

TEST_CASE("EthernetHub takes up to 256 ports, the stations an Ethernet connects (manual 7.0)") {
  const int                                     maxPorts = 256;
  PluggedCable                                  cable;
  std::vector<std::unique_ptr<EthernetHubPort>> ports;
  for (int port = 0; port <= maxPorts; port++) {
    ports.push_back(std::make_unique<EthernetHubPort>());
  }
  for (int port = 0; port < maxPorts; port++) {
    cable.plug(ports[(size_t) port].get());
  }
  CHECK_THROWS_AS(cable.plug(ports.back().get()), std::logic_error);
}

TEST_CASE("EthernetHub plugs a port at the cycle its cable is at, and none while a packet is on the cable, whose start that port did not hear") {
  PluggedCable    cable;
  EthernetHubPort sender;
  EthernetHubPort late;
  EthernetHubPort tooSoon;
  cable.plug(&sender);
  cable.run(5);
  cable.plug(&late);
  CHECK(late.cycles() == 5);
  sender.transmit(CHECKSUM);
  CHECK_THROWS_AS(cable.plug(&tooSoon), std::logic_error);
}

TEST_CASE("EthernetHubPort senses carrier while another port's transmission is on the cable, from a propagation cycle after it starts until its last bit has passed, a bit after it ends, and never its own transmission (manual 7.2: carrier, the envelope of a passing packet)") {
  PluggedCable    cable;
  EthernetHubPort sender;
  EthernetHubPort other;
  cable.plug(&sender);
  cable.plug(&other);
  sender.transmit(0000042);
  cable.run(PROPAGATION_CYCLES - 1);
  CHECK_FALSE(other.carrier());
  cable.run(1);
  CHECK(other.carrier());
  CHECK_FALSE(sender.carrier());
  cable.run(WORD_CYCLES - 1);
  sender.transmit(CHECKSUM);
  cable.run(WORD_CYCLES);
  sender.endTransmission();
  cable.run(PROPAGATION_CYCLES + BIT_CYCLES - 1);
  CHECK(other.carrier());
  cable.run(1);
  CHECK_FALSE(other.carrier());
}

TEST_CASE("EthernetHub ends the carrier of an aborted transmission a bit after the abort, and the word it was sending never arrives (manual 7.3 reset command: an interrupted packet is an incomplete transmission to its receivers)") {
  PluggedCable                   cable;
  EthernetHubPort                sender;
  EthernetHubPort                other;
  EthernetTransceiverObserverSpy observer(&other);
  cable.plug(&sender);
  cable.plug(&other);
  other.attach(&observer);
  sender.transmit(0000042);
  cable.run(10);
  const long long abort = cable.hub()->cycles();
  sender.abortTransmission();
  cable.run(PROPAGATION_CYCLES + 2 * FIRST_WORD_CYCLES);
  CHECK(observer.carrierStarts().size() == 1);
  CHECK(observer.words().empty());
  CHECK(observer.carrierEnds() == std::vector<long long>({abort + PROPAGATION_CYCLES + BIT_CYCLES}));
}

static EthernetPacketEnd endOfPacketCutAfter(int cycles) {
  PluggedCable                   cable;
  EthernetHubPort                sender;
  EthernetHubPort                receiver;
  EthernetTransceiverObserverSpy observer(&receiver);
  cable.plug(&sender);
  cable.plug(&receiver);
  receiver.attach(&observer);
  sender.transmit(0000042);
  cable.run(WORD_CYCLES);
  sender.transmit(0000602);
  cable.run(cycles);
  sender.abortTransmission();
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  REQUIRE(observer.packetEnds().size() == 1);
  return observer.packetEnds()[0];
}

TEST_CASE("EthernetHub ends a packet cut in the middle of a word as incomplete, one cut between two words, whose last word is no checksum of the others, with a bad CRC, and one sent to its end as whole (manual 7.1 EPLOC[12] 'Input CRC bad', EPLOC[15] 'The received packet did not end on a word boundary')") {
  PluggedCable                   cable;
  EthernetHubPort                sender;
  EthernetHubPort                receiver;
  EthernetTransceiverObserverSpy observer(&receiver);
  cable.plug(&sender);
  cable.plug(&receiver);
  receiver.attach(&observer);
  CHECK(endOfPacketCutAfter(10) == EthernetPacketEnd::INCOMPLETE);
  CHECK(endOfPacketCutAfter(WORD_CYCLES) == EthernetPacketEnd::BAD_CRC);
  cable.transmitEveryWordTime(&sender, {0000042, CHECKSUM});
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  CHECK(observer.packetEnds() == std::vector<EthernetPacketEnd>({EthernetPacketEnd::WHOLE}));
}

TEST_CASE("EthernetHub ends a packet that another garbles with a bad CRC or incomplete, though its sender ends it whole, and the next packet is whole again (manual 7.2)") {
  PluggedCable                   cable;
  EthernetHubPort                first;
  EthernetHubPort                second;
  EthernetHubPort                listener;
  EthernetTransceiverObserverSpy observer(&listener);
  cable.plug(&first);
  cable.plug(&second);
  cable.plug(&listener);
  listener.attach(&observer);
  first.transmit(0000042);
  cable.run(WORD_CYCLES);
  second.transmit(0000043);
  first.endTransmission();
  cable.run(10);
  second.abortTransmission();
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  cable.transmitEveryWordTime(&first, {0000044, CHECKSUM});
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  CHECK(observer.packetEnds() == std::vector<EthernetPacketEnd>({EthernetPacketEnd::INCOMPLETE, EthernetPacketEnd::WHOLE}));
}

TEST_CASE("EthernetHub, advanced a cycle after each EthernetController's cycle, carries the packet one controller sends into the input FIFO of another's started receiver, then the checksum word") {
  const std::vector<unsigned short> words       = {0000042, 0000602, 0123456};
  const int                         hostAddress = 042;
  PluggedCable                      cable;
  EthernetHubPort                   senderPort;
  EthernetHubPort                   receiverPort;
  Scheduler                         senderScheduler;
  Scheduler                         receiverScheduler;
  PriorityEncoder                   senderWakeups;
  PriorityEncoder                   receiverWakeups;
  EthernetController                sender(&senderScheduler, &senderWakeups, hostAddress);
  EthernetController                receiver(&receiverScheduler, &receiverWakeups, hostAddress);
  cable.plug(&senderPort);
  cable.plug(&receiverPort);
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
  for (int cycle = 0; cycle < 2000; cycle++) {
    senderScheduler.cycle();
    receiverScheduler.cycle();
    cable.run(1);
  }
  for (unsigned short word : words) {
    CHECK(receiver.readInputFIFO() == word);
  }
  CHECK(receiver.readInputFIFO() == CHECKSUM);
  CHECK(receiver.operationDone());
}

TEST_CASE("EthernetHub tells two ports that start transmitting in the same cycle, too close to sense each other's carrier, of the collision, once each, when the other's leading edge reaches them; the other ports hear nothing of the garbled packets but sense carrier until both have stopped, and hear the next packet whole (manual 7.2: 'collisions can only happen because of delay in sensing carrier'; collisions 'detected at the transceiver')") {
  PluggedCable                   cable;
  EthernetHubPort                first;
  EthernetHubPort                second;
  EthernetHubPort                listener;
  EthernetTransceiverObserverSpy firstObserver(&first);
  EthernetTransceiverObserverSpy secondObserver(&second);
  EthernetTransceiverObserverSpy listenerObserver(&listener);
  cable.plug(&first);
  cable.plug(&second);
  cable.plug(&listener);
  first.attach(&firstObserver);
  second.attach(&secondObserver);
  listener.attach(&listenerObserver);
  const long long start = cable.hub()->cycles();
  first.transmit(0000042);
  second.transmit(0000043);
  cable.run(PROPAGATION_CYCLES + 2 * WORD_CYCLES);
  CHECK(firstObserver.collisions() == std::vector<long long>({start + PROPAGATION_CYCLES}));
  CHECK(secondObserver.collisions() == std::vector<long long>({start + PROPAGATION_CYCLES}));
  CHECK(listener.carrier());
  first.abortTransmission();
  cable.run(WORD_CYCLES);
  CHECK(listener.carrier());
  second.abortTransmission();
  cable.run(PROPAGATION_CYCLES + BIT_CYCLES);
  CHECK_FALSE(listener.carrier());
  CHECK(listenerObserver.carrierStarts().empty());
  CHECK(listenerObserver.words().empty());
  CHECK(listenerObserver.carrierEnds().empty());
  cable.transmitEveryWordTime(&first, {0000044, CHECKSUM});
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  CHECK(listenerObserver.words() == std::vector<unsigned short>({0000044, CHECKSUM}));
  CHECK(firstObserver.collisions().size() == 1);
}

TEST_CASE("EthernetHub carries two packets of one port that are on the cable at the same time, the second started before the first has arrived, whole and one after the other") {
  const int                      gapCycles = 100;
  PluggedCable                   cable;
  EthernetHubPort                sender;
  EthernetHubPort                receiver;
  EthernetTransceiverObserverSpy observer(&receiver);
  cable.plug(&sender);
  cable.plug(&receiver);
  receiver.attach(&observer);
  cable.transmitEveryWordTime(&sender, {0000042, CHECKSUM});
  cable.run(gapCycles);
  cable.transmitEveryWordTime(&sender, {0000043, CHECKSUM});
  CHECK(observer.carrierStarts().empty());
  cable.run(PROPAGATION_CYCLES + FIRST_WORD_CYCLES);
  const long long secondStart = 2 * WORD_CYCLES + gapCycles + PROPAGATION_CYCLES;
  CHECK(observer.carrierStarts() == std::vector<long long>({PROPAGATION_CYCLES, secondStart}));
  CHECK(observer.words() == std::vector<unsigned short>({0000042, CHECKSUM, 0000043, CHECKSUM}));
  CHECK(observer.carrierEnds() == std::vector<long long>({PROPAGATION_CYCLES + FIRST_WORD_CYCLES + WORD_CYCLES, secondStart + FIRST_WORD_CYCLES + WORD_CYCLES}));
}
