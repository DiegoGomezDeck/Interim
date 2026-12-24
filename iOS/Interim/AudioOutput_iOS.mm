#import "AudioOutput_iOS.hpp"

#import "SoundEngine.h"

#import <AVFoundation/AVFoundation.h>


static void runAndWait(dispatch_queue_t queue, dispatch_block_t block) {
  dispatch_semaphore_t done = dispatch_semaphore_create(0);
  dispatch_async(queue, ^{
    block();
    dispatch_semaphore_signal(done);
  });
  dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
}

AudioOutput_iOS::AudioOutput_iOS(id<SoundEngine> engine, NSNotificationCenter* notifications) :
  _playback(dispatch_queue_create("com.consultar.interim.audio", DISPATCH_QUEUE_SERIAL)),
  _engine(engine),
  _notifications(notifications),
  _configurationChanges(nil),
  _interruptions(nil),
  _framesPerSecond([_engine framesPerSecond]),
  _resampling(_framesPerSecond),
  _sink(&_resampling)
{
  play();
}

AudioOutput_iOS::~AudioOutput_iOS() {
  [_notifications removeObserver:_configurationChanges];
  [_notifications removeObserver:_interruptions];
  const id<SoundEngine> engine = _engine;
  runAndWait(_playback, ^{
    [engine stop];
  });
}

void AudioOutput_iOS::play() {
  LockedAudioSink* sink = &_sink;
  [_engine playSound:^(float* levels, int frames) {
    sink->render(levels, frames);
  }];
  restartOnConfigurationChange();
  restartAfterInterruptions();
  start();
}

void AudioOutput_iOS::restartOnConfigurationChange() {
  AudioOutput_iOS* output = this;
  _configurationChanges = [_notifications addObserverForName:AVAudioEngineConfigurationChangeNotification object:_engine queue:nil usingBlock:^(NSNotification* change) {
    NSLog(@"The Alto's sound starts again after the audio configuration changed");
    output->start();
  }];
}

void AudioOutput_iOS::restartAfterInterruptions() {
  AudioOutput_iOS* output = this;
  _interruptions = [_notifications addObserverForName:AVAudioSessionInterruptionNotification object:nil queue:nil usingBlock:^(NSNotification* interruption) {
    NSNumber* type = interruption.userInfo[AVAudioSessionInterruptionTypeKey];
    if (type.unsignedIntegerValue == AVAudioSessionInterruptionTypeEnded) {
      NSLog(@"The Alto's sound starts again after an interruption");
      output->start();
    }
  }];
}

void AudioOutput_iOS::start() {
  const id<SoundEngine> engine = _engine;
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
  const id<SoundEngine> engine  = _engine;
  __block bool          running = false;
  dispatch_sync(_playback, ^{
    running = engine.isRunning;
  });
  return running;
}
