#include "doctest.h"

#include "fakes/NoFreeDescriptors.hpp"
#include "network/SocketCalls.hpp"
#include "network/UDPSocket.hpp"

#include <arpa/inet.h>
#include <stdexcept>
#include <string>


static const int ANY_FREE_PORT = 0;

TEST_CASE("UDPSocket refuses the port another UDPSocket holds, and says which") {
  const SocketCalls calls;
  const UDPSocket   holder(calls, ANY_FREE_PORT);
  const std::string inUse = "UDP port " + std::to_string(holder.localPort()) + " in use";
  CHECK_THROWS_WITH_AS(UDPSocket(calls, holder.localPort()), inUse.c_str(), std::runtime_error);
}

static void openWithNoFreeDescriptors() {
  const SocketCalls       calls;
  const NoFreeDescriptors noFreeDescriptors;
  UDPSocket(calls, ANY_FREE_PORT);
}

TEST_CASE("UDPSocket says it has no socket when the system gives none") {
  CHECK_THROWS_WITH_AS(openWithNoFreeDescriptors(), "no UDP socket", std::runtime_error);
}

TEST_CASE("UDPSocket's endpoint is an IPv4 address and a port in network order, and refuses any other address") {
  const sockaddr_in endpoint = UDPSocket::endpointOf("127.0.0.1", 0xABCD);
  CHECK(ntohl(endpoint.sin_addr.s_addr) == 0x7F000001);
  CHECK(ntohs(endpoint.sin_port) == 0xABCD);
  CHECK_THROWS_WITH_AS(UDPSocket::endpointOf("genesis", 0), "no IPv4 address genesis", std::runtime_error);
}
