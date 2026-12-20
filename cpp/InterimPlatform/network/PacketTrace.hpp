#ifndef PacketTrace_hpp
#define PacketTrace_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "session/EthernetCable.hpp"

#include <ostream>
#include <string>


class PacketTrace : public EthernetCable, public PacketReceiver {
private:
  static const int HOST_BITS = 8;
  static const int HOST_MASK = 0377;

  EthernetCable* const _cable;
  std::ostream&        _lines;
  PacketReceiver*      _receiver;

  void write(const std::string& what, const EthernetPacket& packet);

  static std::string wordsOf(const EthernetPacket& packet);

public:
  PacketTrace(EthernetCable* cable, std::ostream& lines);

  PacketTrace(const PacketTrace&) = delete;

  PacketTrace& operator=(const PacketTrace&) = delete;

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

  void receive(const EthernetPacket& packet) override;

};


#endif
