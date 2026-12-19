#import "TouchMouse.h"

#import "AltoScreenView.h"
#import "InputDevices_iPad.hpp"

@implementation TouchMouse {
  __weak AltoScreenView* _screenView;
  InputDevices_iPad*     _input;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(InputDevices_iPad*)input {
  self = [super init];
  if (self) {
    _screenView = screenView;
    _input      = input;
    UIPanGestureRecognizer* pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(fingerDragged:)];
    pan.maximumNumberOfTouches = 1;
    [self listenToFingersWith:pan];
    [self listenToFingersWith:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(fingerTapped:)]];
    [self listenToFingersWith:[[UIPinchGestureRecognizer alloc] initWithTarget:self action:@selector(fingersPinched:)]];
  }
  return self;
}

- (void)listenToFingersWith:(UIGestureRecognizer*)recognizer {
  recognizer.allowedTouchTypes = @[ @(UITouchTypeDirect) ];
  [_screenView addGestureRecognizer:recognizer];
}

- (void)fingerDragged:(UIPanGestureRecognizer*)pan {
  const CGFloat altoPointsPerPoint = _screenView.altoPointsPerPoint;
  const CGPoint translation        = [pan translationInView:_screenView];
  _input->mouseMoved(translation.x * altoPointsPerPoint, translation.y * altoPointsPerPoint);
  [pan setTranslation:CGPointZero inView:_screenView];
}

- (void)fingerTapped:(UITapGestureRecognizer*)tap {
  _input->mouseButtonDown(MouseButton::RED);
  _input->mouseButtonUp(MouseButton::RED);
}

- (void)fingersPinched:(UIPinchGestureRecognizer*)pinch {
  if (pinch.state != UIGestureRecognizerStateEnded) {
    return;
  }
  if (pinch.scale < 1) {
    [_screenView showPixelPerfect];
  }
  else {
    [_screenView showAntialiased];
  }
}

@end
