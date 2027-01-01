#import <XCTest/XCTest.h>

#import "DrawnDevicesView.h"

@interface DrawnDevicesViewTests : XCTestCase
@end

@implementation DrawnDevicesViewTests

- (void)testShowsTheNameOfThePackOfADriveWhereItsLabelIsLargeEnough {
  const AltoDevice  drive(DeviceKind::SECOND_DIABLO, "Diablo 31", 0, "games");
  const PageRect    large(0, 0, 474, 134);
  const PageRect    small(0, 0, 47, 13);
  DrawnDevicesView* view = [[DrawnDevicesView alloc] initWithFrame:CGRectMake(0, 0, 500, 200)];
  [view showDevices:{ DrawnDevice::namedInside(drive, large) }];
  XCTAssertEqualObjects(view.deviceNames, (@[ @"Diablo 31" ]));
  XCTAssertEqualObjects(view.packNames, (@[ @"games" ]));
  [view showDevices:{ DrawnDevice::namedInside(drive, small) }];
  XCTAssertEqualObjects(view.packNames, @[]);
}

@end
