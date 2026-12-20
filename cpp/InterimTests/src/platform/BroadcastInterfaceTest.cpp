#include "doctest.h"

#include "network/BroadcastInterface.hpp"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <vector>


static const unsigned int UP_BROADCAST = IFF_UP | IFF_BROADCAST;

class InterfaceListFake {
private:
  std::vector<ifaddrs>     _interfaces;
  std::vector<sockaddr_in> _addresses;
  std::vector<std::string> _names;

  sockaddr* addressAt(size_t index) {
    return reinterpret_cast<sockaddr*>(&_addresses[index]);
  }

public:
  explicit InterfaceListFake(size_t count) :
  _interfaces(count),
  _addresses(2 * count),
  _names(count)
  {
  }

  void set(size_t index, const std::string& name, unsigned int flags, const std::string& address, const std::string& broadcast) {
    sockaddr_in& own   = _addresses[2 * index];
    sockaddr_in& all   = _addresses[2 * index + 1];
    ifaddrs&     entry = _interfaces[index];
    own                = {};
    all                = {};
    own.sin_family     = AF_INET;
    all.sin_family     = AF_INET;
    inet_pton(AF_INET, address.c_str(), &own.sin_addr);
    inet_pton(AF_INET, broadcast.c_str(), &all.sin_addr);
    _names[index]       = name;
    entry               = {};
    entry.ifa_name      = &_names[index][0];
    entry.ifa_flags     = flags;
    entry.ifa_addr      = addressAt(2 * index);
    entry.ifa_broadaddr = addressAt(2 * index + 1);
    entry.ifa_next      = index + 1 < _interfaces.size() ? &_interfaces[index + 1] : NULL;
  }

  void setIPv6(size_t index) {
    _addresses[2 * index].sin_family = AF_INET6;
  }

  const ifaddrs* first() const {
    return &_interfaces[0];
  }

};

TEST_CASE("BroadcastInterface chooses the first interface that is up and broadcasts on IPv4, not the loopback, as ContrAlto 2 broadcasts on one interface's subnet") {
  InterfaceListFake interfaces(3);
  interfaces.set(0, "lo", IFF_UP | IFF_LOOPBACK, "127.0.0.1", "0.0.0.0");
  interfaces.set(1, "en1", IFF_BROADCAST, "10.0.0.7", "10.0.0.255");
  interfaces.set(2, "en0", UP_BROADCAST, "192.168.1.20", "192.168.1.255");
  const BroadcastInterface chosen = BroadcastInterface::chosen(interfaces.first(), "");
  CHECK(chosen.name() == "en0");
  CHECK(chosen.address() == "192.168.1.20");
  CHECK(chosen.broadcast() == "192.168.1.255");
}

TEST_CASE("BroadcastInterface chooses the interface it is named") {
  InterfaceListFake interfaces(2);
  interfaces.set(0, "en0", UP_BROADCAST, "192.168.1.20", "192.168.1.255");
  interfaces.set(1, "veth1", UP_BROADCAST, "10.42.0.2", "10.42.0.255");
  const BroadcastInterface chosen = BroadcastInterface::chosen(interfaces.first(), "veth1");
  CHECK(chosen.address() == "10.42.0.2");
  CHECK(chosen.broadcast() == "10.42.0.255");
}

TEST_CASE("BroadcastInterface skips an interface with no IPv4 address") {
  InterfaceListFake interfaces(2);
  interfaces.set(0, "en0", UP_BROADCAST, "192.168.1.20", "192.168.1.255");
  interfaces.set(1, "en0", UP_BROADCAST, "192.168.1.21", "192.168.1.255");
  interfaces.setIPv6(0);
  CHECK(BroadcastInterface::chosen(interfaces.first(), "en0").address() == "192.168.1.21");
}

TEST_CASE("BroadcastInterface tells when no interface broadcasts on IPv4, or none has the name it is given") {
  InterfaceListFake interfaces(1);
  interfaces.set(0, "lo", IFF_UP | IFF_LOOPBACK, "127.0.0.1", "0.0.0.0");
  CHECK_THROWS_WITH_AS(BroadcastInterface::chosen(interfaces.first(), ""), "no interface is up with an IPv4 broadcast address", std::runtime_error);
  CHECK_THROWS_WITH_AS(BroadcastInterface::chosen(interfaces.first(), "en9"), "no interface en9 is up with an IPv4 broadcast address", std::runtime_error);
  CHECK_THROWS_WITH_AS(BroadcastInterface::chosen(NULL, ""), "no interface is up with an IPv4 broadcast address", std::runtime_error);
}

TEST_CASE("BroadcastInterface looks for the interface among this machine's, and tells when none has the name it is given") {
  CHECK_THROWS_WITH_AS(BroadcastInterface::onThisMachine("no-such-if"), "no interface no-such-if is up with an IPv4 broadcast address", std::runtime_error);
}
