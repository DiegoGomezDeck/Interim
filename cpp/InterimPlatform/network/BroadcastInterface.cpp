#include "BroadcastInterface.hpp"

#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stdexcept>


BroadcastInterface::BroadcastInterface(const std::string& name, const std::string& address, const std::string& broadcast) :
  _name(name),
  _address(address),
  _broadcast(broadcast)
{
}

BroadcastInterface BroadcastInterface::chosen(const ifaddrs* interfaces, const std::string& name) {
  for (const ifaddrs* interface = interfaces; interface != NULL; interface = interface->ifa_next) {
    if (isIPv4Broadcast(interface) && (name.empty() || name == interface->ifa_name)) {
      return BroadcastInterface(interface->ifa_name, textOf(interface->ifa_addr), textOf(interface->ifa_broadaddr));
    }
  }
  throw std::runtime_error("no interface " + (name.empty() ? "" : name + " ") + "is up with an IPv4 broadcast address");
}

BroadcastInterface BroadcastInterface::onThisMachine(const std::string& name) {
  ifaddrs* interfaces = NULL;
  if (getifaddrs(&interfaces) < 0) {
    throw std::runtime_error("no network interfaces");
  }
  try {
    const BroadcastInterface interface = chosen(interfaces, name);
    freeifaddrs(interfaces);
    return interface;
  }
  catch (const std::runtime_error&) {
    freeifaddrs(interfaces);
    throw;
  }
}

bool BroadcastInterface::isIPv4Broadcast(const ifaddrs* interface) {
  const unsigned int upBroadcast = IFF_UP | IFF_BROADCAST;
  return (interface->ifa_flags & upBroadcast) == upBroadcast && (interface->ifa_flags & IFF_LOOPBACK) == 0 &&
         interface->ifa_addr != NULL && interface->ifa_addr->sa_family == AF_INET && interface->ifa_broadaddr != NULL;
}

std::string BroadcastInterface::textOf(const sockaddr* address) {
  char text[INET_ADDRSTRLEN] = {};
  inet_ntop(AF_INET, &reinterpret_cast<const sockaddr_in*>(address)->sin_addr, text, sizeof(text));
  return text;
}

const std::string& BroadcastInterface::name() const {
  return _name;
}

const std::string& BroadcastInterface::address() const {
  return _address;
}

const std::string& BroadcastInterface::broadcast() const {
  return _broadcast;
}
