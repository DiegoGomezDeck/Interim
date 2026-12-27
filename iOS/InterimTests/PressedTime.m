#import "PressedTime.h"

#import "PressedLook.h"

static const NSTimeInterval MARGIN = 0.1;

@implementation PressedTime

+ (void)letItPass {
  [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:PressedLook.shortestTime + MARGIN]];
}

@end
