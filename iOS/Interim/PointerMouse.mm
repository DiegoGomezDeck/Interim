#import "PointerMouse.h"

#import "AltoScreenView.h"

#import <UIKit/UIGestureRecognizerSubclass.h>

#include "input/HostPointer.hpp"

@interface PointerMouse () <UIPointerInteractionDelegate>
@end

@implementation PointerMouse {
  __weak AltoScreenView* _screenView;
  HostPointer*           _pointer;
  UIPointerInteraction*  _hiding;
}

- (instancetype)initWithPage:(UIView*)page screenView:(AltoScreenView*)screenView pointer:(HostPointer*)pointer {
  self = [super initWithTarget:nil action:nil];
  if (self) {
    _screenView            = screenView;
    _pointer               = pointer;
    self.allowedTouchTypes = @[ @(UITouchTypeIndirectPointer) ];
    [page addGestureRecognizer:self];
    [page addGestureRecognizer:[[UIHoverGestureRecognizer alloc] initWithTarget:self action:@selector(pointerHovered:)]];
    _hiding = [[UIPointerInteraction alloc] initWithDelegate:self];
    [screenView addInteraction:_hiding];
  }
  return self;
}

- (void)pointerHovered:(UIHoverGestureRecognizer*)hover {
  if ([self isFollowing:hover]) {
    [self moveMouseTo:[hover locationInView:_screenView]];
  }
}

- (BOOL)isFollowing:(UIHoverGestureRecognizer*)hover {
  return hover.state == UIGestureRecognizerStateBegan || hover.state == UIGestureRecognizerStateChanged;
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

- (void)dropThePointer {
  _pointer = nullptr;
}

- (void)followScreenView:(AltoScreenView*)screenView pointer:(HostPointer*)pointer {
  [_screenView removeInteraction:_hiding];
  [screenView addInteraction:_hiding];
  _screenView = screenView;
  _pointer    = pointer;
}

- (void)moveMouseTo:(CGPoint)point {
  if (_pointer == nullptr) {
    return;
  }
  const CGPoint altoPoint = [_screenView altoPointAt:point];
  _pointer->moveTo((int) altoPoint.x, (int) altoPoint.y);
}

- (UIPointerStyle*)pointerInteraction:(UIPointerInteraction*)interaction styleForRegion:(UIPointerRegion*)region {
  return [UIPointerStyle hiddenPointerStyle];
}

@end
