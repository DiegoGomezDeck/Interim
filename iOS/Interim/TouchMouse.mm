#import "TouchMouse.h"

#import "AltoScreenView.h"
#import "InputDevices_iOS.hpp"

#include "input/FingerTap.hpp"

#include <optional>

@implementation TouchMouse {
  __weak AltoScreenView*                _screenView;
  std::shared_ptr<InputDevices_iOS>     _input;
  NSMutableArray<UIGestureRecognizer*>* _recognizers;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(std::shared_ptr<InputDevices_iOS>)input {
  self = [super init];
  if (self) {
    _screenView  = screenView;
    _input       = input;
    _recognizers = [NSMutableArray array];
    UIPanGestureRecognizer* pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(fingerDragged:)];
    pan.maximumNumberOfTouches = 1;
    [self listenToFingersWith:pan];
    for (int fingers = 1; fingers <= FingerTap::MOST_FINGERS; fingers++) {
      [self listenToTapsOf:fingers];
    }
  }
  return self;
}

- (void)listenToTapsOf:(int)fingers {
  UITapGestureRecognizer* tap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(fingerTapped:)];
  tap.numberOfTouchesRequired = (NSUInteger) fingers;
  [self listenToFingersWith:tap];
}

- (void)listenToFingersWith:(UIGestureRecognizer*)recognizer {
  recognizer.allowedTouchTypes = @[ @(UITouchTypeDirect) ];
  [_recognizers addObject:recognizer];
  [_screenView addGestureRecognizer:recognizer];
}

- (void)followScreenView:(AltoScreenView*)screenView {
  for (UIGestureRecognizer* recognizer in _recognizers) {
    [_screenView removeGestureRecognizer:recognizer];
    [screenView addGestureRecognizer:recognizer];
  }
  _screenView = screenView;
}

- (void)fingerDragged:(UIPanGestureRecognizer*)pan {
  const CGFloat altoPointsPerPoint = _screenView.altoPointsPerPoint;
  const CGPoint translation        = [pan translationInView:_screenView];
  _input->mouseMoved(translation.x * altoPointsPerPoint, translation.y * altoPointsPerPoint);
  [pan setTranslation:CGPointZero inView:_screenView];
}

- (void)fingerTapped:(UITapGestureRecognizer*)tap {
  const std::optional<MouseButton> button = FingerTap::buttonOf((int) tap.numberOfTouchesRequired);
  if (button.has_value()) {
    _input->mouseButtonClicked(*button);
  }
}

@end
