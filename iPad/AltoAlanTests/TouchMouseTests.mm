#import "AltoScreenView.h"
#import "InputDevicesComparison.hpp"
#import "InputDevices_iPad.hpp"
#import "MouseButtonsView.h"
#import "TouchMouse.h"

#import <XCTest/XCTest.h>

#include "FrameBufferScreen.hpp"
#include "PacedInput.hpp"
#include "display/FrameBuffer.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"

#include <memory>

static const CGRect TWICE_THE_ALTO_SCREEN = { { 0, 0 }, { 1212, 1616 } };

@interface PanFake : UIPanGestureRecognizer
@property(nonatomic) CGPoint translation;
@end

@implementation PanFake

- (CGPoint)translationInView:(UIView*)view {
  return self.translation;
}

- (void)setTranslation:(CGPoint)translation inView:(UIView*)view {
  self.translation = translation;
}

@end

@interface TouchMouseTests : XCTestCase
@end

@implementation TouchMouseTests {
  FrameBuffer                        _frame;
  InputDevices                       _devices;
  std::unique_ptr<FrameBufferScreen> _screen;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<InputDevices_iPad> _input;
  AltoScreenView*                    _screenView;
  TouchMouse*                        _mouse;
}

- (void)setUp {
  _screen           = std::make_unique<FrameBufferScreen>(&_frame);
  _paced            = std::make_unique<PacedInput>(&_devices);
  _input            = std::make_unique<InputDevices_iPad>(_paced.get());
  _screenView       = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  _screenView.frame = TWICE_THE_ALTO_SCREEN;
  _mouse            = [[TouchMouse alloc] initWithScreenView:_screenView input:_input.get()];
}

- (void)testMovesTheMouseAsManyAltoPointsAsTheFingerCrossesOnTheScreen {
  InputDevices expected;
  PanFake*     pan = [[PanFake alloc] init];
  pan.translation = CGPointMake(20, -10);
  expected.mouseMoved(10, -5);
  [_mouse fingerDragged:pan];
  XCTAssertTrue(InputDevicesComparison::motion(&_devices) == InputDevicesComparison::motion(&expected));
  XCTAssertTrue(CGPointEqualToPoint(pan.translation, CGPointZero));
}

- (void)testClicksRedWithATap {
  const InputDevices idle;
  InputDevices       redDown;
  redDown.mouseButtonDown(MouseButton::RED);
  [_mouse fingerTapped:[[UITapGestureRecognizer alloc] init]];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, redDown));
  _paced->elapse((int) InputPacer::HOLD_CYCLES);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, idle));
}

- (void)testListensToFingersOnTheScreenAndNotToTheMousePointer {
  XCTAssertEqual(_screenView.gestureRecognizers.count, 2u);
  for (UIGestureRecognizer* recognizer in _screenView.gestureRecognizers) {
    XCTAssertEqualObjects(recognizer.allowedTouchTypes, @[ @(UITouchTypeDirect) ]);
  }
}

- (void)testHoldsEachMouseButtonWhileItsButtonOnTheScreenIsTouched {
  const InputDevices idle;
  MouseButtonsView*  buttons  = [[MouseButtonsView alloc] initWithInput:_input.get()];
  const MouseButton  inOrder[] = { MouseButton::RED, MouseButton::YELLOW, MouseButton::BLUE };
  XCTAssertEqual(buttons.arrangedSubviews.count, 3u);
  for (NSUInteger index = 0; index < buttons.arrangedSubviews.count; index++) {
    UIButton*    button = (UIButton*) buttons.arrangedSubviews[index];
    InputDevices buttonDown;
    buttonDown.mouseButtonDown(inOrder[index]);
    [button sendActionsForControlEvents:UIControlEventTouchDown];
    XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, buttonDown), @"%@", button.configuration.title);
    _paced->elapse((int) InputPacer::HOLD_CYCLES);
    [button sendActionsForControlEvents:UIControlEventTouchCancel];
    XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, idle), @"%@", button.configuration.title);
    _paced->elapse((int) InputPacer::HOLD_CYCLES);
  }
}

@end
