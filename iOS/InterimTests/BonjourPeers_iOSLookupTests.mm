#import "BonjourPeers_iOS.hpp"

#import <XCTest/XCTest.h>

#include "DNSServiceFake.hpp"
#include "EthernetPacketWords.hpp"
#include "PacketReceiverSpy.hpp"
#include "network/PeerCable.hpp"

#include <chrono>
#include <map>
#include <string>
#include <thread>

static const int            ANY_FREE_PORT     = 0;
static const int            MAX_RECEIVE_WAITS = 20;
static const uint32_t       WIFI              = 1;
static const uint32_t       USB               = 2;
static const char* const    PEER              = "peer";

class HeardPeer {
private:
  PeerCable         _cable;
  PacketReceiverSpy _receiver;

public:
  HeardPeer() :
  _cable(ANY_FREE_PORT),
  _receiver()
  {
    _cable.registerReceiver(&_receiver);
  }

  int port() const {
    return _cable.localPort();
  }

  bool hears(PeerCable* sending) {
    const size_t heard = _receiver.received().size();
    sending->send(EthernetPacketWords::packetOf({0001042, 0000602}));
    for (int wait = 0; wait < MAX_RECEIVE_WAITS && _receiver.received().size() == heard; wait++) {
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
      _cable.receivePending();
    }
    return _receiver.received().size() > heard;
  }

};

@interface BonjourPeers_iOSLookupTests : XCTestCase
@end

@implementation BonjourPeers_iOSLookupTests

- (void)testJoinsThePeerBonjourFindsOnceItHasItsPortAndItsAddress {
  const DNSServiceFake bonjour;
  PeerCable            cable(ANY_FREE_PORT);
  HeardPeer            peer;
  BonjourPeers_iOS     peers(bonjour, &cable);
  bonjour.find(PEER, WIFI);
  bonjour.resolveTo(peer.port(), PEER, WIFI);
  XCTAssertFalse(peer.hears(&cable));
  bonjour.addressOnLoopback(PEER, WIFI);
  XCTAssertTrue(peer.hears(&cable));
}

- (void)testLeavesThePeerBonjourLoses {
  const DNSServiceFake bonjour;
  PeerCable            cable(ANY_FREE_PORT);
  HeardPeer            peer;
  BonjourPeers_iOS     peers(bonjour, &cable);
  bonjour.find(PEER, WIFI);
  bonjour.resolveTo(peer.port(), PEER, WIFI);
  bonjour.addressOnLoopback(PEER, WIFI);
  bonjour.lose(PEER, WIFI);
  XCTAssertFalse(peer.hears(&cable));
}

- (void)testJoinsAPeerItHadNotYetResolvedWhenItIsFoundOnAnotherInterfaceWithoutAnIPv4Address {
  const DNSServiceFake bonjour;
  PeerCable            cable(ANY_FREE_PORT);
  HeardPeer            peer;
  BonjourPeers_iOS     peers(bonjour, &cable);
  bonjour.find(PEER, WIFI);
  bonjour.find(PEER, USB);
  bonjour.resolveTo(peer.port(), PEER, USB);
  bonjour.resolveTo(peer.port(), PEER, WIFI);
  bonjour.addressOnLoopback(PEER, WIFI);
  XCTAssertTrue(peer.hears(&cable));
}

- (void)testKeepsAPeerLostOnOneInterfaceAtItsAddressOnAnother {
  const DNSServiceFake bonjour;
  PeerCable            cable(ANY_FREE_PORT);
  HeardPeer            onWiFi;
  HeardPeer            onUSB;
  BonjourPeers_iOS     peers(bonjour, &cable);
  bonjour.find(PEER, WIFI);
  bonjour.resolveTo(onWiFi.port(), PEER, WIFI);
  bonjour.addressOnLoopback(PEER, WIFI);
  bonjour.find(PEER, USB);
  bonjour.resolveTo(onUSB.port(), PEER, USB);
  bonjour.addressOnLoopback(PEER, USB);
  bonjour.lose(PEER, USB);
  XCTAssertTrue(onWiFi.hears(&cable));
  bonjour.lose(PEER, WIFI);
  XCTAssertFalse(onWiFi.hears(&cable));
}

- (void)testKeepsWaitingForAPeerWhosePortBonjourDoesNotKnowYet {
  const DNSServiceFake bonjour;
  PeerCable            cable(ANY_FREE_PORT);
  HeardPeer            peer;
  BonjourPeers_iOS     peers(bonjour, &cable);
  bonjour.find(PEER, WIFI);
  bonjour.resolveToNothing(PEER, WIFI);
  bonjour.resolveTo(peer.port(), PEER, WIFI);
  bonjour.addressOnLoopback(PEER, WIFI);
  XCTAssertTrue(peer.hears(&cable));
}

- (void)testAdvertisesEachCableWithANameOfItsOwnSoBonjourRenamesNoneWhileTheOthersLookItUp {
  const DNSServiceFake   bonjour;
  PeerCable              first(ANY_FREE_PORT);
  PeerCable              second(ANY_FREE_PORT);
  const BonjourPeers_iOS firstPeers(bonjour, &first);
  const BonjourPeers_iOS secondPeers(bonjour, &second);
  XCTAssertNotEqual(bonjour.advertisedNames()[0], bonjour.advertisedNames()[1]);
}

- (void)testNeverJoinsItsOwnServiceFoundBeforeBonjourConfirmsItsName {
  const DNSServiceFake bonjour;
  HeardPeer            peer;
  PacketReceiverSpy    receiver;
  PeerCable            cable(ANY_FREE_PORT);
  cable.registerReceiver(&receiver);
  BonjourPeers_iOS     peers(bonjour, &cable);
  const std::string    itself = bonjour.advertisedNames()[0];
  for (const auto& service : std::map<std::string, int>{{itself, cable.localPort()}, {PEER, peer.port()}}) {
    bonjour.find(service.first, WIFI);
    bonjour.resolveTo(service.second, service.first, WIFI);
    bonjour.addressOnLoopback(service.first, WIFI);
  }
  XCTAssertTrue(peer.hears(&cable));
  cable.receivePending();
  XCTAssertTrue(receiver.received().empty());
}

- (void)testAsksBonjourNothingMoreOnceItIsGone {
  const DNSServiceFake bonjour;
  PeerCable            cable(ANY_FREE_PORT);
  {
    BonjourPeers_iOS peers(bonjour, &cable);
    bonjour.find(PEER, WIFI);
  }
  XCTAssertEqual(bonjour.openQuestions(), 0u);
}

@end
