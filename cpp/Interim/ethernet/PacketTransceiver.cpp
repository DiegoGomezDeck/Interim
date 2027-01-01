#include "PacketTransceiver.hpp"

#include "ethernet/EthernetTiming.hpp"

#include <stddef.h>


PacketTransceiver::PacketTransceiver(Scheduler* scheduler) :
  _scheduler(scheduler),
  _noEncapsulation(),
  _encapsulation(&_noEncapsulation),
  _observer(NULL),
  _packetArrival(),
  _wordArrival(),
  _outgoingPacket(),
  _incomingPacket(),
  _incomingWord(0),
  _carrier(false)
{
}

void PacketTransceiver::attach(EthernetTransceiverObserver* observer) {
  _observer = observer;
}

void PacketTransceiver::connect(PacketEncapsulation* encapsulation) {
  _encapsulation = encapsulation;
  _encapsulation->registerReceiver(&_packetArrival);
}

void PacketTransceiver::connectEvents() {
  _packetArrival.connect(this);
  _wordArrival.connect(this);
}

void PacketTransceiver::registerEvents() {
  _scheduler->add("Ethernet word arrival", &_wordArrival);
}

bool PacketTransceiver::carrier() const {
  return _carrier;
}

void PacketTransceiver::transmit(unsigned short word) {
  _outgoingPacket.append(word);
}

void PacketTransceiver::endTransmission() {
  _outgoingPacket.removeLast();
  _encapsulation->send(_outgoingPacket);
  _outgoingPacket.clear();
}

void PacketTransceiver::abortTransmission() {
  _outgoingPacket.clear();
}

void PacketTransceiver::packetArrived(const EthernetPacket& packet) {
  if (_carrier) {
    return;
  }
  _incomingPacket.copyFrom(packet);
  _incomingPacket.append(EthernetPacket::UNCOMPUTED_CHECKSUM);
  _incomingWord = 0;
  _carrier      = true;
  _observer->carrierStarted();
  _scheduler->schedule(&_wordArrival, EthernetTiming::FIRST_WORD_NANOSECONDS);
}

void PacketTransceiver::wordArrived() {
  _observer->wordReceived(_incomingPacket.word(_incomingWord));
  _incomingWord++;
  if (_incomingWord < _incomingPacket.length()) {
    _scheduler->schedule(&_wordArrival, EthernetTiming::WORD_NANOSECONDS);
  } else {
    _carrier = false;
    _observer->carrierEnded(EthernetPacketEnd::WHOLE);
  }
}

void PacketTransceiver::saveTo(SnapshotWriter* writer) const {
  writer->openSection("outgoing packet");
  _outgoingPacket.saveTo(writer);
  writer->closeSection();
  writer->openSection("incoming packet");
  _incomingPacket.saveTo(writer);
  writer->closeSection();
  writer->writeInt("incomingWord", _incomingWord);
  writer->writeBool("carrier", _carrier);
}

void PacketTransceiver::restoreFrom(SnapshotReader* reader) {
  reader->openSection("outgoing packet");
  _outgoingPacket.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("incoming packet");
  _incomingPacket.restoreFrom(reader);
  reader->closeSection();
  _incomingWord = reader->readInt("incomingWord", _incomingWord);
  _carrier      = reader->readBool("carrier", _carrier);
}
