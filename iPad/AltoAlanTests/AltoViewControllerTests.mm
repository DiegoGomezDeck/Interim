#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AltoViewController.h"
#import "InputDevices_iPad.hpp"
#import "InputDevicesComparison.hpp"
#import "KeyPressFake.h"

#import <XCTest/XCTest.h>

#include "PacedInput.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseButton.hpp"

#include <memory>

@interface PointerLockCounter : AltoViewController
@property(nonatomic) int  pointerLockRequests;
@property(nonatomic) BOOL lockedByTheSystem;
@end

@implementation PointerLockCounter

- (BOOL)isPointerLocked {
  return self.lockedByTheSystem;
}

- (void)setNeedsUpdateOfPrefersPointerLocked {
  self.pointerLockRequests++;
}

@end

@interface AltoViewControllerTests : XCTestCase
@end

@implementation AltoViewControllerTests {
  AltoScreenFake                     _screen;
  InputDevices                       _devices;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<InputDevices_iPad> _input;
  AltoViewController*                _controller;
  NSSet<UIPress*>*                   _pressesOfA;
}

- (void)setUp {
  _paced      = std::make_unique<PacedInput>(&_devices);
  _input      = std::make_unique<InputDevices_iPad>(_paced.get());
  _controller = [[AltoViewController alloc] initWithScreenView:[[AltoScreenView alloc] initWithScreen:&_screen] input:_input.get()];
  _pressesOfA = [NSSet setWithObject:[[KeyPressFake alloc] initWithKeyCode:UIKeyboardHIDUsageKeyboardA]];
}

- (void)testPressesAndReleasesTheAltoKeysOfTheKeyboard {
  [_controller pressesBegan:_pressesOfA withEvent:nil];
  XCTAssertTrue(_paced->pacer()->isAnyKeyDown());
  [_controller pressesEnded:_pressesOfA withEvent:nil];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
}

- (void)testReleasesTheKeysWhosePressesTheSystemCancels {
  [_controller pressesBegan:_pressesOfA withEvent:nil];
  [_controller pressesCancelled:_pressesOfA withEvent:nil];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
}

- (void)testCanBecomeFirstResponderToReceiveTheKeyboard {
  XCTAssertTrue(_controller.canBecomeFirstResponder);
}

- (void)testPrefersThePointerLockedSoTheMouseOnlyMovesTheAltoCursor {
  XCTAssertTrue(_controller.prefersPointerLocked);
}

- (void)testAsksForThePointerLockAgainWhenTheSystemDropsItOrTheAppComesBack {
  PointerLockCounter* controller = [[PointerLockCounter alloc] initWithScreenView:nil input:nullptr];
  controller.pointerLockRequests = 0;
  [NSNotificationCenter.defaultCenter postNotificationName:UIPointerLockStateDidChangeNotification object:nil];
  XCTAssertEqual(controller.pointerLockRequests, 1);
  [NSNotificationCenter.defaultCenter postNotificationName:UISceneDidActivateNotification object:nil];
  XCTAssertEqual(controller.pointerLockRequests, 2);
}

- (void)testMovesTheAltoMouseByItsMotionOnlyWhileThePointerIsLocked {
  InputDevices        moved;
  PointerLockCounter* controller = [[PointerLockCounter alloc] initWithScreenView:nil input:_input.get()];
  moved.mouseMoved(4, 3);
  [controller mouseMovedByX:4 y:3];
  controller.lockedByTheSystem = YES;
  [controller mouseMovedByX:4 y:3];
  _input->handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(&_devices) == InputDevicesComparison::motion(&moved));
}

- (void)testPressesYellowWithTheMiddleButtonAndBlueWithTheRightOne {
  InputDevices yellowDown;
  yellowDown.mouseButtonDown(MouseButton::YELLOW);
  [_controller mouseMiddleButtonPressed:YES];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, yellowDown));
  [_controller mouseMiddleButtonPressed:NO];
  [_controller mouseRightButtonPressed:YES];
  _paced->elapse((int) InputPacer::HOLD_CYCLES);
  _paced->elapse((int) InputPacer::HOLD_CYCLES);
  InputDevices blueDown;
  blueDown.mouseButtonDown(MouseButton::BLUE);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, blueDown));
}

@end
