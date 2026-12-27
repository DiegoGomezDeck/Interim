#include "PacketTrace.hpp"

#include "words/Octal.hpp"


PacketTrace::PacketTrace(EthernetCable* cable, std::ostream& lines) :
  _cable(cable),
  _lines(lines),
  _receiver(NULL)
{
  _cable->registerReceiver(this);
}

PacketTrace::PacketTrace(UDPEncapsulation* cable, std::ostream& lines) :
  PacketTrace(static_cast<EthernetCable*>(cable), lines)
{
  cable->registerObserver(this);
}

void PacketTrace::registerReceiver(PacketReceiver* receiver) {
  _receiver = receiver;
}

void PacketTrace::send(const EthernetPacket& packet) {
  write("sent", packet);
  _cable->send(packet);
}

void PacketTrace::receivePending() {
  _cable->receivePending();
}

void PacketTrace::dropPending() {
  _cable->dropPending();
}

void PacketTrace::receive(const EthernetPacket& packet) {
  write("received", packet);
  if (_receiver != NULL) {
    _receiver->receive(packet);
  }
}

void PacketTrace::couldNotSendTo(const std::string& destination) {
  _lines << "lost: could not send it to " << destination << "\n" << std::flush;
}

void PacketTrace::write(const std::string& what, const EthernetPacket& packet) {
  _lines << what;
  if (packet.length() > 0) {
    const int addresses = packet.word(0);
    _lines << " to " << Octal::text(addresses >> HOST_BITS) << " from " << Octal::text(addresses & HOST_MASK) << ",";
  }
  if (packet.length() > 1) {
    _lines << " type " << Octal::text(packet.word(1)) << ",";
  }
  _lines << " " << wordsOf(packet) << "\n" << std::flush;
}

std::string PacketTrace::wordsOf(const EthernetPacket& packet) {
  return std::to_string(packet.length()) + (packet.length() == 1 ? " word" : " words");
}
