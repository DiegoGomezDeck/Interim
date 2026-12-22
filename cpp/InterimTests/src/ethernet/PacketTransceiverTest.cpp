#include "doctest.h"

#include "ethernet/PacketTransceiver.hpp"
#include "fakes/EthernetTransceiverObserverSpy.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"
#include "timing/Scheduler.hpp"

#include <vector>


TEST_CASE("PacketTransceiver sends the words a transmission carried, but its last, the CRC word, through its PacketEncapsulation as one packet once the transmission ends, as ContrAlto 2's UDP frames hold no CRC") {
  const std::vector<unsigned short> words    = {0001042, 0000602, 0123456};
  const unsigned short              checksum = 0177777;
  Scheduler                         scheduler;
  PacketEncapsulationSpy            encapsulation;
  PacketTransceiver                 transceiver(&scheduler);
  transceiver.connect(&encapsulation);
  for (unsigned short word : words) {
    transceiver.transmit(word);
  }
  transceiver.transmit(checksum);
  CHECK(encapsulation.sent().empty());
  transceiver.endTransmission();
  REQUIRE(encapsulation.sent().size() == 1);
  CHECK(encapsulation.sent()[0] == words);
}

TEST_CASE("PacketTransceiver sends nothing of an aborted transmission, and starts the next packet afresh") {
  const std::vector<unsigned short> words    = {0001042, 0000602};
  const unsigned short              checksum = 0177777;
  Scheduler                         scheduler;
  PacketEncapsulationSpy            encapsulation;
  PacketTransceiver                 transceiver(&scheduler);
  transceiver.connect(&encapsulation);
  transceiver.transmit(0777);
  transceiver.abortTransmission();
  for (unsigned short word : words) {
    transceiver.transmit(word);
  }
  transceiver.transmit(checksum);
  transceiver.endTransmission();
  REQUIRE(encapsulation.sent().size() == 1);
  CHECK(encapsulation.sent()[0] == words);
}

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

TEST_CASE("PacketTransceiver plays a packet its encapsulation delivers at the cable's pace: carrier at once, the first word once the sync bit and its 16 bits have passed, 34 microcycles later, each next word 32 microcycles later, then the CRC word, uncomputed ones, and carrier ends with it (manual 7.2: sync bit, two clock periods a bit)") {
  const std::vector<unsigned short> words           = {0042001, 0000602};
  const unsigned short              checksum        = 0177777;
  const int                         firstWordCycles = 34;
  const int                         wordCycles      = 32;
  Scheduler                         scheduler;
  PacketEncapsulationSpy            encapsulation;
  PacketTransceiver                 transceiver(&scheduler);
  EthernetTransceiverObserverSpy    observer(&scheduler);
  transceiver.connectEvents();
  transceiver.attach(&observer);
  transceiver.connect(&encapsulation);
  run(scheduler, 10);
  const long long start = scheduler.cycles();
  encapsulation.deliver(words);
  run(scheduler, firstWordCycles + 3 * wordCycles);
  CHECK(observer.carrierStarts() == std::vector<long long>({start}));
  CHECK(observer.words() == std::vector<unsigned short>({0042001, 0000602, checksum}));
  CHECK(observer.wordCycles() == std::vector<long long>({start + firstWordCycles, start + firstWordCycles + wordCycles, start + firstWordCycles + 2 * wordCycles}));
  CHECK(observer.carrierEnds() == std::vector<long long>({start + firstWordCycles + 2 * wordCycles}));
}

TEST_CASE("PacketTransceiver loses a packet its encapsulation delivers while it plays another, the cable carrying one packet at a time, and plays the next one delivered after") {
  const std::vector<unsigned short> first    = {0042001};
  const std::vector<unsigned short> second   = {0042002};
  const std::vector<unsigned short> third    = {0042003};
  const unsigned short              checksum = 0177777;
  Scheduler                         scheduler;
  PacketEncapsulationSpy            encapsulation;
  PacketTransceiver                 transceiver(&scheduler);
  EthernetTransceiverObserverSpy    observer(&scheduler);
  transceiver.connectEvents();
  transceiver.attach(&observer);
  transceiver.connect(&encapsulation);
  encapsulation.deliver(first);
  run(scheduler, 40);
  encapsulation.deliver(second);
  run(scheduler, 100);
  encapsulation.deliver(third);
  run(scheduler, 100);
  CHECK(observer.carrierStarts().size() == 2);
  CHECK(observer.words() == std::vector<unsigned short>({0042001, checksum, 0042003, checksum}));
  CHECK(observer.carrierEnds().size() == 2);
}

TEST_CASE("PacketTransceiver senses carrier while it plays a packet, so the encoder of an Alto on a host interface defers to it") {
  const std::vector<unsigned short> words = {0042001};
  Scheduler                         scheduler;
  PacketEncapsulationSpy            encapsulation;
  PacketTransceiver                 transceiver(&scheduler);
  EthernetTransceiverObserverSpy    observer(&scheduler);
  transceiver.connectEvents();
  transceiver.attach(&observer);
  transceiver.connect(&encapsulation);
  CHECK_FALSE(transceiver.carrier());
  encapsulation.deliver(words);
  CHECK(transceiver.carrier());
  run(scheduler, 34 + 32 - 1);
  CHECK(transceiver.carrier());
  scheduler.cycle();
  CHECK_FALSE(transceiver.carrier());
}
