#import "BonjourPeers_iOS.hpp"

#import <XCTest/XCTest.h>

#include "PacketReceiverSpy.hpp"
#include "ethernet/EthernetPacket.hpp"
#include "network/PeerCable.hpp"

#include <vector>

static const int            ANY_FREE_PORT = 0;
static const int            MAX_TRIES     = 400;
static const NSTimeInterval TRY_SECONDS   = 0.1;
static const unsigned short FROM_FIRST    = 0001042;
static const unsigned short FROM_SECOND   = 0001043;
static const unsigned short NOTHING_HEARD = 0;

static EthernetPacket packetOf(unsigned short word) {
  EthernetPacket packet;
  packet.append(word);
  packet.append(0000602);
  return packet;
}

static unsigned short firstWordHeardBy(const PacketReceiverSpy& receiver) {
  return receiver.received().empty() ? NOTHING_HEARD : receiver.received()[0][0];
}

@interface BonjourPeers_iOSTests : XCTestCase
@end

@implementation BonjourPeers_iOSTests

- (void)sendFrom:(PeerCable*)sending word:(unsigned short)word until:(PeerCable*)receiving hears:(const PacketReceiverSpy&)receiver {
  for (int tries = 0; tries < MAX_TRIES && receiver.received().empty(); tries++) {
    sending->send(packetOf(word));
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
    receiving->receivePending();
  }
}

- (void)testAdvertisesTheServiceTypeTheAppDeclaresForLocalNetworkPrivacy {
  NSArray* services = NSBundle.mainBundle.infoDictionary[@"NSBonjourServices"];
  XCTAssertTrue([services containsObject:@(BonjourPeers_iOS::SERVICE_TYPE)], @"%@", services);
}

- (void)testJoinsTwoPeerCablesThatFindEachOtherByBonjourSoAPacketGoesBothWays {
  PeerCable         first(ANY_FREE_PORT);
  PeerCable         second(ANY_FREE_PORT);
  PacketReceiverSpy firstReceiver;
  PacketReceiverSpy secondReceiver;
  first.registerReceiver(&firstReceiver);
  second.registerReceiver(&secondReceiver);
  BonjourPeers_iOS  firstPeers(&first);
  BonjourPeers_iOS  secondPeers(&second);
  [self sendFrom:&first word:FROM_FIRST until:&second hears:secondReceiver];
  [self sendFrom:&second word:FROM_SECOND until:&first hears:firstReceiver];
  XCTAssertEqual(firstWordHeardBy(secondReceiver), FROM_FIRST);
  XCTAssertEqual(firstWordHeardBy(firstReceiver), FROM_SECOND);
}

- (void)testNeverHasAPeerCableHearItsOwnPackets {
  PeerCable         only(ANY_FREE_PORT);
  PeerCable         other(ANY_FREE_PORT);
  PacketReceiverSpy onlyReceiver;
  PacketReceiverSpy otherReceiver;
  only.registerReceiver(&onlyReceiver);
  other.registerReceiver(&otherReceiver);
  BonjourPeers_iOS  onlyPeers(&only);
  BonjourPeers_iOS  otherPeers(&other);
  [self sendFrom:&only word:FROM_FIRST until:&other hears:otherReceiver];
  only.receivePending();
  XCTAssertFalse(otherReceiver.received().empty());
  XCTAssertTrue(onlyReceiver.received().empty());
}

@end
