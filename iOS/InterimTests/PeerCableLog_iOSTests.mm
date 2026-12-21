#import "PeerCableLog_iOS.hpp"

#import <XCTest/XCTest.h>

@interface PeerCableLog_iOSTests : XCTestCase
@end

@implementation PeerCableLog_iOSTests

- (void)testLogsThePeerItCouldNotSendAPacketTo {
  XCTAssertEqualObjects(@(PeerCableLog_iOS::lineFor("Interim on iPad").c_str()), @"Interim cable: could not send a packet to Interim on iPad");
}

@end
