#import "SoundEngineFake.h"

const int SOUND_ENGINE_FAKE_FRAMES_PER_SECOND = 44100;

@interface SoundEngineFake ()
@property(atomic, readwrite) int                    starts;
@property(atomic, readwrite, copy) SoundRender      render;
@property(atomic, readwrite, getter=isRunning) BOOL running;
@end

@implementation SoundEngineFake

- (int)framesPerSecond {
  return SOUND_ENGINE_FAKE_FRAMES_PER_SECOND;
}

- (void)playSound:(SoundRender)render {
  self.render = render;
}

- (BOOL)startAndReturnError:(NSError**)error {
  self.starts++;
  self.running = YES;
  return YES;
}

- (void)stop {
  self.running = NO;
}

@end
