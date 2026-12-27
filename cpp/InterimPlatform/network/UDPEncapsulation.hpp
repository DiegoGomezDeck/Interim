#ifndef UDPEncapsulation_hpp
#define UDPEncapsulation_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "network/CableObserver.hpp"
#include "network/PacketSocket.hpp"
#include "network/SocketCalls.hpp"
#include "session/EthernetCable.hpp"

#include <map>
#include <netinet/in.h>
#include <string>


class UDPEncapsulation : public EthernetCable {
private:
  PacketSocket                             _socket;
  const std::map<std::string, sockaddr_in> _destination;

public:
  UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  UDPEncapsulation(const UDPEncapsulation&) = delete;

  UDPEncapsulation& operator=(const UDPEncapsulation&) = delete;

  int localPort() const;

  void registerObserver(CableObserver* observer);

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

  void dropPending() override;

};


#endif
