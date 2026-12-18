#import "TypedTouchFake.h"

@implementation TypedTouchFake

- (UITouchType)type {
  return self.touchType;
}

- (CGPoint)locationInView:(UIView*)view {
  return self.location;
}

@end
