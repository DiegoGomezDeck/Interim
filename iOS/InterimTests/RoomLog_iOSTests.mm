#import "RoomLog_iOS.hpp"

#import <XCTest/XCTest.h>

@interface RoomLog_iOSTests : XCTestCase
@end

@implementation RoomLog_iOSTests

- (void)testLogsHowLongTheScreenAndTheInputWaitedForTheAltos {
  XCTAssertEqualObjects(@(RoomLog_iOS::lineForWait(5230.4).c_str()), @"Interim room: the screen and the input waited for the Altos 5230 ms");
}

- (void)testLogsHowLongAnAltoTookToReadItsPacks {
  XCTAssertEqualObjects(@(RoomLog_iOS::lineForReady("Host 3: Ivy", 2310.2).c_str()), @"Interim room: Host 3: Ivy read its packs and is ready in 2310 ms");
}

- (void)testLogsTheSpeedOfAnAltoThatIsLate {
  const Speed halfOfRealTime(2941176, 1000, 20, 1000);
  XCTAssertEqualObjects(@(RoomLog_iOS::lineForSpeed("Host 3: Ivy", halfOfRealTime).c_str()), @"Interim room: Host 3: Ivy is late: 2.9 Mcycles/s · 0.50× real time · 50.0 ms/frame");
}

@end
