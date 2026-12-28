#import "LogSink_iOS.hpp"
#import "LoggedLines.h"

#import <XCTest/XCTest.h>

@interface LogSink_iOSTests : XCTestCase
@end

@implementation LogSink_iOSTests

- (void)testWritesTheLineWholeInTheLogOfTheSystem {
  NSDate* const start = NSDate.date;
  LogSink_iOS().write("Interim: 102: Spruce is ready in 2310 ms, 100%");
  XCTAssertTrue([[LoggedLines since:start] containsObject:@"Interim: 102: Spruce is ready in 2310 ms, 100%"]);
}

@end
