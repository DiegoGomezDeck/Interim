#include "doctest.h"

#include "ethernet/PacketTransceiver.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"

#include <vector>


TEST_CASE("PacketTransceiver sends the words a transmission carried, but its last, the CRC word, through its PacketEncapsulation as one packet once the transmission ends, as ContrAlto 2's UDP frames hold no CRC") {
  const std::vector<unsigned short> words    = {0001042, 0000602, 0123456};
  const unsigned short              checksum = 0177777;
  PacketEncapsulationSpy            encapsulation;
  PacketTransceiver                 transceiver;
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
  PacketEncapsulationSpy            encapsulation;
  PacketTransceiver                 transceiver;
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
