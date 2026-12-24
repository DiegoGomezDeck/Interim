#import "SpeakerEngine.h"

#import <TargetConditionals.h>
#import <XCTest/XCTest.h>

@interface SpeakerEngineTests : XCTestCase
@end

@implementation SpeakerEngineTests

- (BOOL)setUpWithError:(NSError**)error {
  XCTSkipIf(TARGET_OS_SIMULATOR, @"The simulator ends the app when the sound server of the Mac does not answer");
  return YES;
}

- (void)testRunsAtTheSampleRateOfTheDeviceOutput {
  XCTAssertGreaterThan([[SpeakerEngine engineOverOtherSounds] framesPerSecond], 0);
}

- (void)testRunsOnceItIsStartedAndUntilItIsStopped {
  SpeakerEngine* engine = [SpeakerEngine engineOverOtherSounds];
  [engine playSound:^(float* levels, int frames) {
    memset(levels, 0, (size_t) frames * sizeof(float));
  }];
  XCTAssertTrue([engine startAndReturnError:nil]);
  XCTAssertTrue(engine.isRunning);
  [engine stop];
  XCTAssertFalse(engine.isRunning);
}

@end
