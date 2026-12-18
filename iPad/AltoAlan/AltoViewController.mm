#import "AltoViewController.h"

#import "AltoScreenView.h"
#import "InputDevices_iPad.hpp"
#import "MouseButtonsView.h"
#import "TouchMouse.h"

static const CGFloat MOUSE_BUTTONS_HEIGHT = 60;

@implementation AltoViewController {
  AltoScreenView*    _screenView;
  InputDevices_iPad* _input;
  HardwareMouse*     _mouse;
  TouchMouse*        _touchMouse;
  MouseButtonsView*  _mouseButtons;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(InputDevices_iPad*)input {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _screenView   = screenView;
    _input        = input;
    _mouse        = [[HardwareMouse alloc] initWithListener:self];
    _touchMouse   = [[TouchMouse alloc] initWithScreenView:screenView input:input];
    _mouseButtons = [[MouseButtonsView alloc] initWithInput:input];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [self.view addSubview:_screenView];
  [self.view addSubview:_mouseButtons];
  [self fitScreenView];
  [self placeMouseButtons];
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
    [_screenView.centerXAnchor constraintEqualToAnchor:self.view.centerXAnchor],
    [_screenView.topAnchor constraintEqualToAnchor:self.view.topAnchor],
  ]];
}

- (void)placeMouseButtons {
  UILayoutGuide* safeArea = self.view.safeAreaLayoutGuide;
  _mouseButtons.translatesAutoresizingMaskIntoConstraints = NO;
  [NSLayoutConstraint activateConstraints:@[
    [_mouseButtons.topAnchor constraintEqualToAnchor:_screenView.bottomAnchor],
    [_mouseButtons.bottomAnchor constraintEqualToAnchor:safeArea.bottomAnchor],
    [_mouseButtons.leadingAnchor constraintEqualToAnchor:safeArea.leadingAnchor],
    [_mouseButtons.trailingAnchor constraintEqualToAnchor:safeArea.trailingAnchor],
    [_mouseButtons.heightAnchor constraintGreaterThanOrEqualToConstant:MOUSE_BUTTONS_HEIGHT],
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

- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures {
  return UIRectEdgeBottom;
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
