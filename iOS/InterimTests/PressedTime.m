#import "PressedTime.h"

#import "PressedLook.h"

static const NSTimeInterval MARGIN = 0.1;

@implementation PressedTime

+ (void)letItPass {
  [self runFor:PressedLook.shortestTime];
  [self runFor:MARGIN];
}

+ (void)runFor:(NSTimeInterval)seconds {
  [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:seconds]];
}

@end
