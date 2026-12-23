#import <XCTest/XCTest.h>

#include "fakes/ReferenceSnapshot.hpp"

@interface SnapshotPortsTests : XCTestCase
@end

@implementation SnapshotPortsTests

- (void)testOpensTheSnapshotTheNativePortSavedInTheRoomItCarriesAndRunsOnFromItAsFromItsOwn {
  const RoomSnapshot native = ReferenceSnapshot::savedByNative();
  XCTAssertEqual(native.roomFileOr(RoomFile("rooms/today.json", "{}")).json(), ReferenceSnapshot::file().json());
  XCTAssertEqual(ReferenceSnapshot::goneOnFrom(native), ReferenceSnapshot::goneOnFrom(ReferenceSnapshot::savedHere()));
}

- (void)testSavesTheSameBytesAsEveryOtherPortForTheSameAltoAfterTheSameCycles {
  XCTAssertEqual(ReferenceSnapshot::contentOf(ReferenceSnapshot::savedHere()), ReferenceSnapshot::CONTENT);
}

@end
