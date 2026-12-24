#import "SoundEngine.h"

#import <AVFoundation/AVFoundation.h>

@interface SpeakerEngine : AVAudioEngine <SoundEngine>

+ (instancetype)engineOverOtherSounds;

@end
