#import "AudioOutput_iOS.hpp"

#import <AVFoundation/AVFoundation.h>
#import <XCTest/XCTest.h>

#include "audio/ResamplingAudioSink.hpp"

#include <vector>

static const int            FRAMES    = 4;
static const unsigned short HALF_UP   = 0140000;
static const float          UNTOUCHED = 2.0f;

@interface AVAudioEngineSpy : AVAudioEngine
@property(atomic, readonly) int starts;
@end

@implementation AVAudioEngineSpy

- (BOOL)startAndReturnError:(NSError**)error {
  _starts++;
  return [super startAndReturnError:error];
}

@end

static int startsOnceItsQueueIsDone(AVAudioEngineSpy* engine, const AudioOutput_iOS& output) {
  output.isPlaying();
  return engine.starts;
}

@interface AudioOutput_iOSTests : XCTestCase
@end

@implementation AudioOutput_iOSTests {
  AVAudioEngineSpy*     _engine;
  NSNotificationCenter* _notifications;
}

- (void)setUp {
  _engine        = [[AVAudioEngineSpy alloc] init];
  _notifications = [[NSNotificationCenter alloc] init];
}

- (void)testPlaysAtTheSampleRateOfTheDeviceOutput {
  AudioOutput_iOS output;
  XCTAssertGreaterThan(output.framesPerSecond(), 0);
}

- (void)testPlaysOnceItsQueueHasStartedTheEngine {
  AudioOutput_iOS output;
  XCTAssertTrue(output.isPlaying());
}

- (void)testStartsItsEngineAgainWhenTheConfigurationOfTheEngineChanges {
  AudioOutput_iOS output(_engine, _notifications);
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 1);
  [_notifications postNotificationName:AVAudioEngineConfigurationChangeNotification object:_engine];
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 2);
}

- (void)testStartsItsEngineAgainOnceAnInterruptionOfTheSoundEnds {
  AudioOutput_iOS output(_engine, _notifications);
  [self interruption:AVAudioSessionInterruptionTypeBegan];
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 1);
  [self interruption:AVAudioSessionInterruptionTypeEnded];
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 2);
}

- (void)interruption:(AVAudioSessionInterruptionType)type {
  [_notifications postNotificationName:AVAudioSessionInterruptionNotification object:AVAudioSession.sharedInstance userInfo:@{ AVAudioSessionInterruptionTypeKey : @(type) }];
}

- (void)testRendersSilenceBeforeTheAltoWritesASample {
  AudioOutput_iOS    output;
  std::vector<float> levels(FRAMES, UNTOUCHED);
  output.sink()->render(levels.data(), FRAMES);
  XCTAssertTrue(levels == std::vector<float>(FRAMES, 0.0f));
}

- (void)testRendersTheSamplesTheAltoWritesOnceTheirLatencyHasPassed {
  AudioOutput_iOS    output;
  const int          latencyFrames = output.framesPerSecond() / 10;
  std::vector<float> levels((size_t) latencyFrames + FRAMES, UNTOUCHED);
  output.sink()->writeSample(ResamplingAudioSink::LATENCY_CYCLES, HALF_UP);
  output.sink()->render(levels.data(), (int) levels.size());
  XCTAssertEqual(levels.back(), 0.5f);
}

@end
