#import "SilentEngine.h"

static const int FRAMES_PER_SECOND = 48000;

@implementation SilentEngine

- (BOOL)isRunning {
  return NO;
}

- (int)framesPerSecond {
  return FRAMES_PER_SECOND;
}

- (void)playSound:(SoundRender)render {
}

- (BOOL)startAndReturnError:(NSError**)error {
  return YES;
}

- (void)stop {
}

@end
