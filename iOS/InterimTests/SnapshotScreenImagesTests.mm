#import "SnapshotScreenImages.hpp"

#import "InterimBundle.hpp"
#import "MillisClockFake.hpp"

#import <XCTest/XCTest.h>

#include "RoomJSON.hpp"
#include "files/PROMImageFiles.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <vector>

static const int SOME_SCANLINES = 100000;

@interface SnapshotScreenImagesTests : XCTestCase
@end

@implementation SnapshotScreenImagesTests

- (NSString*)fileNamed:(NSString*)name {
  return [NSTemporaryDirectory() stringByAppendingPathComponent:[@"InterimTests-SnapshotScreenImages-" stringByAppendingString:name]];
}

- (void)testMakesAnImageOfTheScreenOfEachAltoOfTheSnapshot {
  const PROMImageFiles proms(InterimBundle::promFolder());
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           session(RoomJSON::read("one.json", "{\"drive0\": null}").machine(0).run(), &proms, "", &host);
  session.session()->machine()->run(SOME_SCANLINES);
  NSString* const file = [self fileNamed:@"two.snapshot"];
  RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot(), session.snapshot() }).writeTo(file.UTF8String);
  NSArray<UIImage*>* images = SnapshotScreenImages::of(file.UTF8String);
  XCTAssertEqual(images.count, 2u);
  XCTAssertTrue(CGSizeEqualToSize(images[0].size, CGSizeMake(90, 120)));
  XCTAssertNotEqualObjects(UIImagePNGRepresentation(images[0]), UIImagePNGRepresentation(SnapshotScreenImages::blank()));
}

- (void)testMakesNoImageOfASnapshotThatCannotBeRead {
  XCTAssertEqual(SnapshotScreenImages::of([self fileNamed:@"missing.snapshot"].UTF8String).count, 0u);
}

@end
