#import "AltoScreenView.h"
#import "InputDevicesComparison.hpp"
#import "InputDevices_iOS.hpp"
#import "RoomOfOneFake.hpp"
#import "TouchMouse.h"

#import <XCTest/XCTest.h>

#include "display/FrameBuffer.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "input/PacedInput.hpp"
#include "screen/FrameBufferScreen.hpp"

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
  std::unique_ptr<RoomOfOneFake>     _room;
  std::shared_ptr<InputDevices_iOS>  _input;
  AltoScreenView*                    _screenView;
  TouchMouse*                        _mouse;
}

- (void)setUp {
  _screen           = std::make_unique<FrameBufferScreen>(&_frame);
  _paced            = std::make_unique<PacedInput>(&_devices);
  _room             = std::make_unique<RoomOfOneFake>(_paced.get());
  _input            = std::make_shared<InputDevices_iOS>(_room->focus(), _room->lock());
  _screenView       = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  _screenView.frame = TWICE_THE_ALTO_SCREEN;
  [_screenView layoutIfNeeded];
  _mouse            = [[TouchMouse alloc] initWithScreenView:_screenView input:_input];
}

- (void)testMovesTheMouseAsManyAltoPointsAsTheFingerCrossesOnTheScreen {
  InputDevices expected;
  PacedInput   expectedPaced(&expected);
  PanFake*     pan = [[PanFake alloc] init];
  pan.translation = CGPointMake(20, -10);
  expectedPaced.mouseMoved(10, -5);
  [_mouse fingerDragged:pan];
  _input->handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(_paced.get(), &_devices) == InputDevicesComparison::motion(&expectedPaced, &expected));
  XCTAssertTrue(CGPointEqualToPoint(pan.translation, CGPointZero));
}

- (void)testClicksRedWithATapOfOneFinger {
  [self checkThatATapOf:1 clicks:MouseButton::RED];
}

- (void)testClicksBlueWithATapOfTwoFingers {
  [self checkThatATapOf:2 clicks:MouseButton::BLUE];
}

- (void)testClicksYellowWithATapOfThreeFingers {
  [self checkThatATapOf:3 clicks:MouseButton::YELLOW];
}

- (void)testListensToTheTapsOfOneTwoAndThreeFingersAndWaitsForNoSecondTap {
  NSMutableArray<NSNumber*>* fingers = [NSMutableArray array];
  for (UIGestureRecognizer* recognizer in _screenView.gestureRecognizers) {
    if ([recognizer isKindOfClass:UITapGestureRecognizer.class]) {
      [fingers addObject:@(((UITapGestureRecognizer*) recognizer).numberOfTouchesRequired)];
      XCTAssertEqual(((UITapGestureRecognizer*) recognizer).numberOfTapsRequired, 1u);
    }
  }
  XCTAssertEqualObjects(fingers, (@[ @1, @2, @3 ]));
}

- (void)testKeepsRedDownForATapWhileTheRedButtonIsHeld {
  const InputDevices idle;
  InputDevices       redDown;
  redDown.mouseButtonDown(MouseButton::RED);
  _input->mouseButtonDown(MouseButton::RED);
  [_mouse fingerTapped:[[UITapGestureRecognizer alloc] init]];
  _paced->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, redDown));
  _input->mouseButtonUp(MouseButton::RED);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, idle));
}

- (void)testListensToFingersOnTheScreenAndNotToTheMousePointer {
  XCTAssertEqual(_screenView.gestureRecognizers.count, 4u);
  for (UIGestureRecognizer* recognizer in _screenView.gestureRecognizers) {
    XCTAssertEqualObjects(recognizer.allowedTouchTypes, @[ @(UITouchTypeDirect) ]);
  }
}

- (void)testListensToFingersOnTheScreenOfTheAltoTheRoomFocusesOnly {
  AltoScreenView* focused = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  [_mouse followScreenView:focused];
  XCTAssertEqual(_screenView.gestureRecognizers.count, 0u);
  XCTAssertEqual(focused.gestureRecognizers.count, 4u);
}

- (void)testListensToNoScreenInTheOverviewOfARoom {
  [_mouse followScreenView:nil];
  XCTAssertEqual(_screenView.gestureRecognizers.count, 0u);
}

- (void)checkThatATapOf:(NSUInteger)fingers clicks:(MouseButton)button {
  const InputDevices      idle;
  InputDevices            buttonDown;
  UITapGestureRecognizer* tap = [[UITapGestureRecognizer alloc] init];
  tap.numberOfTouchesRequired = fingers;
  buttonDown.mouseButtonDown(button);
  [_mouse fingerTapped:tap];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, buttonDown));
  _paced->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, idle));
}

@end
