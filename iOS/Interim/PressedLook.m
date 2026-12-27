#import "PressedLook.h"

#import "PressedVeil.h"

#import <objc/runtime.h>

static const NSTimeInterval SHORTEST_TIME = 0.2;

@implementation PressedLook {
  void (^_change)(BOOL isPressed);
  BOOL           _isPressed;
  CFTimeInterval _began;
  NSTimer*       _ending;
}

+ (NSTimeInterval)shortestTime {
  return SHORTEST_TIME;
}

+ (instancetype)follow:(UIControl*)control {
  return [self follow:control with:[[PressedVeil alloc] initWithFrame:CGRectZero]];
}

+ (instancetype)followRound:(UIControl*)control {
  PressedVeil* veil = [[PressedVeil alloc] initWithFrame:CGRectZero];
  veil.isRound = YES;
  return [self follow:control with:veil];
}

+ (instancetype)follow:(UIControl*)control with:(PressedVeil*)veil {
  PressedLook* look = [self over:control with:veil];
  [control addTarget:look action:@selector(press) forControlEvents:UIControlEventTouchDown | UIControlEventTouchDragEnter];
  [control addTarget:look action:@selector(letGo) forControlEvents:UIControlEventTouchUpInside];
  [control addTarget:look action:@selector(cancel) forControlEvents:UIControlEventTouchUpOutside | UIControlEventTouchDragExit | UIControlEventTouchCancel];
  [control addTarget:look action:@selector(flash) forControlEvents:UIControlEventPrimaryActionTriggered];
  objc_setAssociatedObject(control, @selector(follow:), look, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
  return look;
}

+ (instancetype)over:(UIView*)view {
  return [self over:view with:[[PressedVeil alloc] initWithFrame:CGRectZero]];
}

+ (instancetype)over:(UIView*)view with:(PressedVeil*)veil {
  __weak UIView* const covered = view;
  return [[self alloc] initWithChange:^(BOOL isPressed) {
    if (isPressed) {
      [veil cover:covered];
    }
    else {
      [veil removeFromSuperview];
    }
  }];
}

- (instancetype)initWithChange:(void (^)(BOOL isPressed))change {
  self = [super init];
  if (self) {
    _change = [change copy];
  }
  return self;
}

- (void)press {
  [_ending invalidate];
  _began     = CACurrentMediaTime();
  _isPressed = YES;
  _change(YES);
}

- (void)letGo {
  if (!_isPressed) {
    return;
  }
  [_ending invalidate];
  _ending = [NSTimer timerWithTimeInterval:MAX(0, _began + SHORTEST_TIME - CACurrentMediaTime()) repeats:NO block:^(NSTimer* timer) {
    [self cancel];
  }];
  [NSRunLoop.mainRunLoop addTimer:_ending forMode:NSRunLoopCommonModes];
}

- (void)cancel {
  [_ending invalidate];
  _isPressed = NO;
  _change(NO);
}

- (void)flash {
  if (!_isPressed) {
    [self press];
  }
  [self letGo];
}

- (void)hold:(BOOL)isHeld {
  if (isHeld) {
    [self press];
  }
  else {
    [self letGo];
  }
}

@end
