#import "SoundEngine.h"

extern const int SOUND_ENGINE_FAKE_FRAMES_PER_SECOND;

@interface SoundEngineFake : NSObject <SoundEngine>

@property(atomic, readonly) int               starts;
@property(atomic, readonly, copy) SoundRender render;

@end
