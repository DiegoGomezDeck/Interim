#import "SilentEngine.h"

#import <XCTest/XCTest.h>

@interface SilentEngineTests : XCTestCase
@end

@implementation SilentEngineTests

- (void)testStartsAndStopsWithoutEverAskingForSound {
  SilentEngine* engine = [[SilentEngine alloc] init];
  __block BOOL  asked  = NO;
  [engine playSound:^(float* levels, int frames) {
    asked = YES;
  }];
  XCTAssertTrue([engine startAndReturnError:nil]);
  XCTAssertFalse(engine.isRunning);
  [engine stop];
  XCTAssertFalse(asked);
  XCTAssertGreaterThan([engine framesPerSecond], 0);
}

@end
