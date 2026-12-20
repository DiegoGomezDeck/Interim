#import "AudioOutput_iOS.hpp"

#import <XCTest/XCTest.h>

#include "audio/ResamplingAudioSink.hpp"

#include <vector>

static const int            FRAMES    = 4;
static const unsigned short HALF_UP   = 0140000;
static const float          UNTOUCHED = 2.0f;

@interface AudioOutput_iOSTests : XCTestCase
@end

@implementation AudioOutput_iOSTests

- (void)testPlaysAtTheSampleRateOfTheDeviceOutput {
  AudioOutput_iOS output;
  XCTAssertGreaterThan(output.framesPerSecond(), 0);
}

- (void)testPlaysOnceItsQueueHasStartedTheEngine {
  AudioOutput_iOS output;
  XCTAssertTrue(output.isPlaying());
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
