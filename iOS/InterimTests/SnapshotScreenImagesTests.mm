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

- (void)testMakesAnImageOfTheScreenOfEachAltoOfTheSnapshot {
  const PROMImageFiles proms(InterimBundle::promFolder());
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           session(RoomJSON::read("one.json", "{\"drive0\": null}").machine(0).run(), &proms, "", &host);
  session.session()->machine()->run(SOME_SCANLINES);
  NSArray<UIImage*>* images = SnapshotScreenImages::of(RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot(), session.snapshot() }));
  XCTAssertEqual(images.count, 2u);
  XCTAssertTrue(CGSizeEqualToSize(images[0].size, CGSizeMake(90, 120)));
  XCTAssertNotEqualObjects(UIImagePNGRepresentation(images[0]), UIImagePNGRepresentation(SnapshotScreenImages::blank()));
}

@end
