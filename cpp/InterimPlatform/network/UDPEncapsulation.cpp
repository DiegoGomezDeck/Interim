#include "UDPEncapsulation.hpp"

#include "network/UDPSocket.hpp"


static const SocketCalls SYSTEM_SOCKET_CALLS;

UDPEncapsulation::UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  UDPEncapsulation(SYSTEM_SOCKET_CALLS, localPort, ownAddress, destinationAddress, destinationPort)
{
}

UDPEncapsulation::UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  _socket(calls, localPort),
  _destination({{destinationAddress, UDPSocket::endpointOf(destinationAddress, destinationPort)}})
{
  _socket.ignoreSource(UDPSocket::endpointOf(ownAddress, _socket.localPort()));
  _socket.enableBroadcast();
}

int UDPEncapsulation::localPort() const {
  return _socket.localPort();
}

void UDPEncapsulation::registerObserver(CableObserver* observer) {
  _socket.registerObserver(observer);
}

void UDPEncapsulation::registerReceiver(PacketReceiver* receiver) {
  _socket.registerReceiver(receiver);
}

void UDPEncapsulation::send(const EthernetPacket& packet) {
  _socket.sendToEach(_destination, packet);
}

void UDPEncapsulation::receivePending() {
  _socket.receivePending();
}

void UDPEncapsulation::dropPending() {
  _socket.dropPending();
}
