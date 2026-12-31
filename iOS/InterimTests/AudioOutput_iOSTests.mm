#import "AudioOutput_iOS.hpp"
#import "SoundEngineFake.h"

#import <AVFoundation/AVFoundation.h>
#import <XCTest/XCTest.h>

#include "audio/ResamplingAudioSink.hpp"

#include <vector>

static const int            ALTOS     = 2;
static const int            FRAMES    = 4;
static const unsigned short HALF_UP   = 0140000;
static const float          UNTOUCHED = 2.0f;

static int startsOnceItsQueueIsDone(SoundEngineFake* engine, const AudioOutput_iOS& output) {
  output.isPlaying();
  return engine.starts;
}

@interface AudioOutput_iOSTests : XCTestCase
@end

@implementation AudioOutput_iOSTests {
  SoundEngineFake*      _engine;
  NSNotificationCenter* _notifications;
}

- (void)setUp {
  _engine        = [[SoundEngineFake alloc] init];
  _notifications = [[NSNotificationCenter alloc] init];
}

- (void)testPlaysAtTheRateOfItsEngine {
  AudioOutput_iOS output(ALTOS, _engine, _notifications);
  XCTAssertEqual(output.framesPerSecond(), SOUND_ENGINE_FAKE_FRAMES_PER_SECOND);
}

- (void)testPlaysOnceItsQueueHasStartedTheEngine {
  AudioOutput_iOS output(ALTOS, _engine, _notifications);
  XCTAssertTrue(output.isPlaying());
}

- (void)testStartsItsEngineAgainWhenTheConfigurationOfTheEngineChanges {
  AudioOutput_iOS output(ALTOS, _engine, _notifications);
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 1);
  [_notifications postNotificationName:AVAudioEngineConfigurationChangeNotification object:_engine];
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 2);
}

- (void)testStartsItsEngineAgainOnceAnInterruptionOfTheSoundEnds {
  AudioOutput_iOS output(ALTOS, _engine, _notifications);
  [self interruption:AVAudioSessionInterruptionTypeBegan];
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 1);
  [self interruption:AVAudioSessionInterruptionTypeEnded];
  XCTAssertEqual(startsOnceItsQueueIsDone(_engine, output), 2);
}

- (void)interruption:(AVAudioSessionInterruptionType)type {
  [_notifications postNotificationName:AVAudioSessionInterruptionNotification object:nil userInfo:@{ AVAudioSessionInterruptionTypeKey : @(type) }];
}

- (void)testStopsItsEngineOnceItIsGone {
  {
    AudioOutput_iOS output(ALTOS, _engine, _notifications);
    XCTAssertTrue(output.isPlaying());
  }
  XCTAssertFalse(_engine.isRunning);
}

- (void)testRendersSilenceBeforeTheAltoWritesASample {
  AudioOutput_iOS    output(ALTOS, _engine, _notifications);
  std::vector<float> levels(FRAMES, UNTOUCHED);
  _engine.render(levels.data(), FRAMES);
  XCTAssertTrue(levels == std::vector<float>(FRAMES, 0.0f));
}

- (void)testRendersTheSamplesTheAltoWritesOnceTheirLatencyHasPassed {
  AudioOutput_iOS    output(ALTOS, _engine, _notifications);
  const int          latencyFrames = output.framesPerSecond() / 10;
  std::vector<float> levels((size_t) latencyFrames + FRAMES, UNTOUCHED);
  output.speakers()->speakerOf(0)->writeSample(ResamplingAudioSink::LATENCY_CYCLES, HALF_UP);
  _engine.render(levels.data(), (int) levels.size());
  XCTAssertEqual(levels.back(), 0.5f);
}

- (void)testRendersTheSoundOfTheHardwareUntilItIsSwitchedOff {
  AudioOutput_iOS    output(ALTOS, _engine, _notifications);
  std::vector<float> levels((size_t) output.framesPerSecond() / 10, UNTOUCHED);
  output.hardwareSound()->noisesOf(1)->writeNoise(0, HardwareNoise::RUNNING, 1);
  _engine.render(levels.data(), (int) levels.size());
  XCTAssertNotEqual(levels.back(), 0.0f);
  output.hardwareSound()->switchTo(false);
  _engine.render(levels.data(), (int) levels.size());
  XCTAssertEqual(levels.back(), 0.0f);
}

- (void)testRendersTheSamplesOfAnAltoWithoutTheFocusALittleLower {
  AudioOutput_iOS    output(ALTOS, _engine, _notifications);
  const int          latencyFrames = output.framesPerSecond() / 10;
  std::vector<float> levels((size_t) latencyFrames + FRAMES, UNTOUCHED);
  output.speakers()->speakerOf(1)->writeSample(ResamplingAudioSink::LATENCY_CYCLES, HALF_UP);
  _engine.render(levels.data(), (int) levels.size());
  XCTAssertGreaterThan(levels.back(), 0.3f);
  XCTAssertLessThan(levels.back(), 0.4f);
}

@end
