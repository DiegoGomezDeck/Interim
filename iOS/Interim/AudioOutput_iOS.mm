#import "AudioOutput_iOS.hpp"

#import <AVFoundation/AVFoundation.h>

#include <cmath>


static const AVAudioChannelCount MONO                      = 1;
static const int                 DEFAULT_FRAMES_PER_SECOND = 48000;

static int framesPerSecondOf(AVAudioEngine* engine) {
  const int rate = (int) std::lround([engine.outputNode inputFormatForBus:0].sampleRate);
  return rate > 0 ? rate : DEFAULT_FRAMES_PER_SECOND;
}

AudioOutput_iOS::AudioOutput_iOS() :
  _engine([[AVAudioEngine alloc] init]),
  _framesPerSecond(framesPerSecondOf(_engine)),
  _resampling(_framesPerSecond),
  _sink(&_resampling)
{
  play();
}

AudioOutput_iOS::~AudioOutput_iOS() {
  [_engine stop];
}

void AudioOutput_iOS::play() {
  [AVAudioSession.sharedInstance setCategory:AVAudioSessionCategoryAmbient error:nil];
  AVAudioFormat*     format = [[AVAudioFormat alloc] initStandardFormatWithSampleRate:_framesPerSecond channels:MONO];
  LockedAudioSink*   sink   = &_sink;
  AVAudioSourceNode* source = [[AVAudioSourceNode alloc] initWithFormat:format renderBlock:^OSStatus(BOOL* isSilence, const AudioTimeStamp* timestamp, AVAudioFrameCount frames, AudioBufferList* output) {
    sink->render((float*) output->mBuffers[0].mData, (int) frames);
    return noErr;
  }];
  [_engine attachNode:source];
  [_engine connect:source to:_engine.mainMixerNode format:format];
  NSError* error = nil;
  if (![_engine startAndReturnError:&error]) {
    NSLog(@"The Alto's sound cannot play: %@", error);
  }
}

LockedAudioSink* AudioOutput_iOS::sink() {
  return &_sink;
}

int AudioOutput_iOS::framesPerSecond() const {
  return _framesPerSecond;
}
