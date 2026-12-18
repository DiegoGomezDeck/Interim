#import "PointerMouse.h"

#import "AltoScreenView.h"

#import <UIKit/UIGestureRecognizerSubclass.h>

#include "MouseFollower.hpp"

@interface PointerMouse () <UIPointerInteractionDelegate>
@end

@implementation PointerMouse {
  __weak AltoScreenView* _screenView;
  MouseFollower*         _mouseFollower;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView mouseFollower:(MouseFollower*)mouseFollower {
  self = [super initWithTarget:nil action:nil];
  if (self) {
    _screenView            = screenView;
    _mouseFollower         = mouseFollower;
    self.allowedTouchTypes = @[ @(UITouchTypeIndirectPointer) ];
    [screenView addGestureRecognizer:self];
    [screenView addGestureRecognizer:[[UIHoverGestureRecognizer alloc] initWithTarget:self action:@selector(pointerHovered:)]];
    [screenView addInteraction:[[UIPointerInteraction alloc] initWithDelegate:self]];
  }
  return self;
}

- (void)pointerHovered:(UIHoverGestureRecognizer*)hover {
  [self moveMouseTo:[hover locationInView:_screenView]];
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  [self moveMouseTo:[touches.anyObject locationInView:_screenView]];
}

- (void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  [self moveMouseTo:[touches.anyObject locationInView:_screenView]];
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  self.state = UIGestureRecognizerStateFailed;
}

- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  self.state = UIGestureRecognizerStateFailed;
}

- (void)moveMouseTo:(CGPoint)point {
  const CGPoint altoPoint = [_screenView altoPointAt:point];
  _mouseFollower->follow((int) altoPoint.x, (int) altoPoint.y);
}

- (UIPointerStyle*)pointerInteraction:(UIPointerInteraction*)interaction styleForRegion:(UIPointerRegion*)region {
  return [UIPointerStyle hiddenPointerStyle];
}

@end
