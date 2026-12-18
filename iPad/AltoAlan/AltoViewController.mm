#import "AltoViewController.h"

#import "AltoScreenView.h"
#import "InputDevices_iPad.hpp"

@implementation AltoViewController {
  AltoScreenView*    _screenView;
  InputDevices_iPad* _input;
  HardwareMouse*     _mouse;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(InputDevices_iPad*)input {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _screenView = screenView;
    _input      = input;
    _mouse      = [[HardwareMouse alloc] initWithListener:self];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [self.view addSubview:_screenView];
  [self fitScreenView];
}

- (void)fitScreenView {
  const CGSize        size      = _screenView.intrinsicContentSize;
  NSLayoutConstraint* fillWidth = [_screenView.widthAnchor constraintEqualToAnchor:self.view.widthAnchor];
  fillWidth.priority                                    = UILayoutPriorityRequired - 1;
  _screenView.translatesAutoresizingMaskIntoConstraints = NO;
  [NSLayoutConstraint activateConstraints:@[
    fillWidth,
    [_screenView.widthAnchor constraintEqualToAnchor:_screenView.heightAnchor multiplier:size.width / size.height],
    [_screenView.widthAnchor constraintLessThanOrEqualToAnchor:self.view.widthAnchor],
    [_screenView.heightAnchor constraintLessThanOrEqualToAnchor:self.view.heightAnchor],
    [_screenView.centerXAnchor constraintEqualToAnchor:self.view.centerXAnchor],
    [_screenView.centerYAnchor constraintEqualToAnchor:self.view.centerYAnchor],
  ]];
}

- (void)viewDidAppear:(BOOL)animated {
  [super viewDidAppear:animated];
  [self becomeFirstResponder];
}

- (BOOL)canBecomeFirstResponder {
  return YES;
}

- (void)pressesBegan:(NSSet<UIPress*>*)presses withEvent:(UIPressesEvent*)event {
  NSSet<UIPress*>* unhandled = [presses objectsPassingTest:^BOOL(UIPress* press, BOOL* stop) {
    return press.key == nil || !self->_input->keyDown((int) press.key.keyCode);
  }];
  if (unhandled.count > 0) {
    [super pressesBegan:unhandled withEvent:event];
  }
}

- (void)pressesEnded:(NSSet<UIPress*>*)presses withEvent:(UIPressesEvent*)event {
  NSSet<UIPress*>* unhandled = [self pressesNotReleased:presses];
  if (unhandled.count > 0) {
    [super pressesEnded:unhandled withEvent:event];
  }
}

- (void)pressesCancelled:(NSSet<UIPress*>*)presses withEvent:(UIPressesEvent*)event {
  NSSet<UIPress*>* unhandled = [self pressesNotReleased:presses];
  if (unhandled.count > 0) {
    [super pressesCancelled:unhandled withEvent:event];
  }
}

- (NSSet<UIPress*>*)pressesNotReleased:(NSSet<UIPress*>*)presses {
  return [presses objectsPassingTest:^BOOL(UIPress* press, BOOL* stop) {
    return press.key == nil || !self->_input->keyUp((int) press.key.keyCode);
  }];
}

- (void)mouseMovedByX:(double)dx y:(double)dy {
  _input->mouseMoved(dx, dy);
}

- (void)mouseLeftButtonPressed:(BOOL)pressed {
  if (pressed) {
    _input->leftButtonDown();
  }
  else {
    _input->leftButtonUp();
  }
}

- (void)mouseMiddleButtonPressed:(BOOL)pressed {
  [self mouseButton:MouseButton::YELLOW pressed:pressed];
}

- (void)mouseRightButtonPressed:(BOOL)pressed {
  [self mouseButton:MouseButton::BLUE pressed:pressed];
}

- (void)mouseButton:(MouseButton)button pressed:(BOOL)pressed {
  if (pressed) {
    _input->mouseButtonDown(button);
  }
  else {
    _input->mouseButtonUp(button);
  }
}

- (BOOL)prefersPointerLocked {
  return YES;
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
