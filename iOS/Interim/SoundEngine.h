#import <Foundation/Foundation.h>

typedef void (^SoundRender)(float* levels, int frames);

@protocol SoundEngine <NSObject>

@property(readonly, getter=isRunning) BOOL running;

- (int)framesPerSecond;

- (void)playSound:(SoundRender)render;

- (BOOL)startAndReturnError:(NSError**)error;

- (void)stop;

@end
