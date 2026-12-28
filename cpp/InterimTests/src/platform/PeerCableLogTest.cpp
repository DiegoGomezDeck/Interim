#include "doctest.h"

#include "fakes/LogSinkSpy.hpp"
#include "network/PeerCableLog.hpp"

#include <string>
#include <vector>


TEST_CASE("PeerCableLog writes a line for each peer that joins or leaves the cable") {
  LogSinkSpy   sink;
  PeerCableLog log(&sink);
  log.peerJoined("iPad", "192.168.1.20");
  log.peerLeft("iPad", "192.168.1.20");
  CHECK(sink.lines() == std::vector<std::string>{ "Interim: peer 192.168.1.20 joined the cable", "Interim: peer 192.168.1.20 left the cable" });
}

TEST_CASE("PeerCableLog writes once that no packet reaches a peer, until that peer joins again") {
  LogSinkSpy   sink;
  PeerCableLog log(&sink);
  log.couldNotSendTo("iPad");
  log.couldNotSendTo("iPad");
  CHECK(sink.lines() == std::vector<std::string>{ "Interim: could not send a packet to iPad" });
  log.peerJoined("iPad", "192.168.1.20");
  log.couldNotSendTo("iPad");
  CHECK(sink.lines().size() == 3);
}
