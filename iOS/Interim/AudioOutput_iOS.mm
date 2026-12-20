#import "AudioOutput_iOS.hpp"

#import <AVFoundation/AVFoundation.h>

#include <cmath>


static const AVAudioChannelCount MONO                      = 1;
static const int                 DEFAULT_FRAMES_PER_SECOND = 48000;

static AVAudioEngine* playbackEngine() {
  [AVAudioSession.sharedInstance setCategory:AVAudioSessionCategoryPlayback withOptions:AVAudioSessionCategoryOptionMixWithOthers error:nil];
  return [[AVAudioEngine alloc] init];
}

static int framesPerSecondOf(AVAudioEngine* engine) {
  const int rate = (int) std::lround([engine.outputNode inputFormatForBus:0].sampleRate);
  return rate > 0 ? rate : DEFAULT_FRAMES_PER_SECOND;
}

AudioOutput_iOS::AudioOutput_iOS() :
  _engine(playbackEngine()),
  _playback(dispatch_queue_create("com.consultar.interim.audio", DISPATCH_QUEUE_SERIAL)),
  _restarts(nil),
  _framesPerSecond(framesPerSecondOf(_engine)),
  _resampling(_framesPerSecond),
  _sink(&_resampling)
{
  play();
}

AudioOutput_iOS::~AudioOutput_iOS() {
  [NSNotificationCenter.defaultCenter removeObserver:_restarts];
  AVAudioEngine* engine = _engine;
  dispatch_sync(_playback, ^{
    [engine stop];
  });
}

void AudioOutput_iOS::play() {
  AVAudioFormat*     format = [[AVAudioFormat alloc] initStandardFormatWithSampleRate:_framesPerSecond channels:MONO];
  LockedAudioSink*   sink   = &_sink;
  AVAudioSourceNode* source = [[AVAudioSourceNode alloc] initWithFormat:format renderBlock:^OSStatus(BOOL* isSilence, const AudioTimeStamp* timestamp, AVAudioFrameCount frames, AudioBufferList* output) {
    sink->render((float*) output->mBuffers[0].mData, (int) frames);
    return noErr;
  }];
  [_engine attachNode:source];
  [_engine connect:source to:_engine.mainMixerNode format:format];
  restartOnConfigurationChange();
  start();
}

void AudioOutput_iOS::restartOnConfigurationChange() {
  AudioOutput_iOS* output = this;
  _restarts = [NSNotificationCenter.defaultCenter addObserverForName:AVAudioEngineConfigurationChangeNotification object:_engine queue:nil usingBlock:^(NSNotification* change) {
    NSLog(@"The Alto's sound starts again after the audio configuration changed");
    output->start();
  }];
}

void AudioOutput_iOS::start() {
  AVAudioEngine* engine = _engine;
  dispatch_async(_playback, ^{
    NSError* error = nil;
    if (![engine startAndReturnError:&error]) {
      NSLog(@"The Alto's sound cannot play: %@", error);
    }
  });
}

LockedAudioSink* AudioOutput_iOS::sink() {
  return &_sink;
}

int AudioOutput_iOS::framesPerSecond() const {
  return _framesPerSecond;
}

bool AudioOutput_iOS::isPlaying() const {
  AVAudioEngine* engine  = _engine;
  __block bool   running = false;
  dispatch_sync(_playback, ^{
    running = engine.isRunning;
  });
  return running;
}
