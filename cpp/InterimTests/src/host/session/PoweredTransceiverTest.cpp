#include "doctest.h"

#include "fakes/CycleClockFake.hpp"
#include "fakes/EthernetTransceiverObserverSpy.hpp"
#include "fakes/EthernetTransceiverSpy.hpp"
#include "session/PoweredTransceiver.hpp"

#include <vector>


TEST_CASE("PoweredTransceiver passes on to the cable's transceiver what the Alto's Ethernet board does, and the carrier back") {
  const CycleClockFake           clock;
  EthernetTransceiverSpy         cable(&clock);
  EthernetTransceiverObserverSpy observer(&clock);
  PoweredTransceiver             transceiver(&cable);
  transceiver.attach(&observer);
  CHECK(cable.hasObserver());
  CHECK_FALSE(transceiver.carrier());
  cable.setCarrier(true);
  CHECK(transceiver.carrier());
  transceiver.transmit(0123);
  transceiver.transmit(0456);
  transceiver.endTransmission();
  CHECK(cable.words() == std::vector<unsigned short>({ 0123, 0456 }));
  CHECK(cable.ends() == 1);
  transceiver.transmit(0123);
  transceiver.abortTransmission();
  CHECK(cable.aborts() == 1);
}

TEST_CASE("PoweredTransceiver cuts the packet on its way when the Alto loses its power, once") {
  const CycleClockFake   clock;
  EthernetTransceiverSpy cable(&clock);
  PoweredTransceiver     transceiver(&cable);
  transceiver.transmit(0123);
  transceiver.powerOff();
  transceiver.powerOff();
  CHECK(cable.aborts() == 1);
}

TEST_CASE("PoweredTransceiver sends nothing to the cable when the Alto loses its power between packets") {
  const CycleClockFake   clock;
  EthernetTransceiverSpy cable(&clock);
  PoweredTransceiver     transceiver(&cable);
  transceiver.powerOff();
  transceiver.transmit(0123);
  transceiver.endTransmission();
  transceiver.powerOff();
  transceiver.transmit(0123);
  transceiver.abortTransmission();
  transceiver.powerOff();
  CHECK(cable.aborts() == 1);
  CHECK(cable.ends() == 1);
}
