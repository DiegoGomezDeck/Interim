#import "SpeakerEngine.h"

#include <math.h>

static const AVAudioChannelCount MONO                      = 1;
static const int                 DEFAULT_FRAMES_PER_SECOND = 48000;

@implementation SpeakerEngine

+ (instancetype)engineOverOtherSounds {
  dispatch_semaphore_t done = dispatch_semaphore_create(0);
  dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
    [AVAudioSession.sharedInstance setCategory:AVAudioSessionCategoryPlayback withOptions:AVAudioSessionCategoryOptionMixWithOthers error:nil];
    dispatch_semaphore_signal(done);
  });
  dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
  return [[self alloc] init];
}

- (int)framesPerSecond {
  const int rate = (int) lround([self.outputNode inputFormatForBus:0].sampleRate);
  return rate > 0 ? rate : DEFAULT_FRAMES_PER_SECOND;
}

- (void)playSound:(SoundRender)render {
  AVAudioFormat*     format = [[AVAudioFormat alloc] initStandardFormatWithSampleRate:[self framesPerSecond] channels:MONO];
  AVAudioSourceNode* source = [[AVAudioSourceNode alloc] initWithFormat:format renderBlock:^OSStatus(BOOL* isSilence, const AudioTimeStamp* timestamp, AVAudioFrameCount frames, AudioBufferList* output) {
    render((float*) output->mBuffers[0].mData, (int) frames);
    return noErr;
  }];
  [self attachNode:source];
  [self connect:source to:self.mainMixerNode format:format];
}

@end
