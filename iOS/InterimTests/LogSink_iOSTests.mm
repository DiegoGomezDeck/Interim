#import "LogSink_iOS.hpp"
#import "LoggedLines.h"

#import <XCTest/XCTest.h>

static const double LIMIT       = 10;
static const double TRY_SECONDS = 0.1;

@interface LogSink_iOSTests : XCTestCase
@end

@implementation LogSink_iOSTests

- (BOOL)logShows:(NSString*)line {
  NSDate* const aLittleBefore = [NSDate dateWithTimeIntervalSinceNow:-1];
  NSDate* const giveUp        = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  BOOL          shown         = NO;
  while (!shown && giveUp.timeIntervalSinceNow > 0) {
    shown = [[LoggedLines since:aLittleBefore] containsObject:line];
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
  }
  return shown;
}

- (void)testWritesTheLineWholeInTheLogOfTheSystem {
  LogSink_iOS().write("Interim: 102: Spruce is ready in 2310 ms, 100%");
  XCTAssertTrue([self logShows:@"Interim: 102: Spruce is ready in 2310 ms, 100%"]);
}

@end
