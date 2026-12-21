#import "InputDevices_iOS.hpp"
#import "RoomOfOneFake.hpp"

#import "InputDevicesComparison.hpp"

#import <UIKit/UIKit.h>
#import <XCTest/XCTest.h>

#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "input/PacedInput.hpp"

@interface InputDevices_iOSMouseTests : XCTestCase
@end

@implementation InputDevices_iOSMouseTests

- (void)testMovesTheAltoMouse {
  InputDevices     expected;
  PacedInput       expectedPaced(&expected);
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  expectedPaced.mouseMoved(3, -2);
  input.mouseMoved(3, -2);
  input.handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(&paced, &devices) == InputDevicesComparison::motion(&expectedPaced, &expected));
}

- (void)testCarriesTheFractionsOfAPointToTheNextMove {
  InputDevices     expected;
  PacedInput       expectedPaced(&expected);
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  expectedPaced.mouseMoved(1, -1);
  input.mouseMoved(0.5, -0.5);
  input.handOverMotion();
  input.mouseMoved(0.5, -0.5);
  input.handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(&paced, &devices) == InputDevicesComparison::motion(&expectedPaced, &expected));
}

- (void)testHandsOverTheMovesOfAFrameAsOneBecauseAMouseSendsThemFasterThanTheAltoTakesThem {
  InputDevices     expected;
  PacedInput       expectedPaced(&expected);
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  expectedPaced.mouseMoved(5, 3);
  for (int move = 0; move < 5; move++) {
    input.mouseMoved(1, 0.6);
  }
  input.handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(&paced, &devices) == InputDevicesComparison::motion(&expectedPaced, &expected));
}

- (void)testPressesAndReleasesAMouseButton {
  const InputDevices idle;
  InputDevices       blueDown;
  InputDevices       devices;
  PacedInput         paced(&devices);
  RoomOfOneFake      room(&paced);
  InputDevices_iOS   input(room.focus(), room.lock());
  blueDown.mouseButtonDown(MouseButton::BLUE);
  input.mouseButtonDown(MouseButton::BLUE);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, blueDown));
  [self holdOn:&paced];
  input.mouseButtonUp(MouseButton::BLUE);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, idle));
}

- (void)testPressesRedWithTheLeftButton {
  InputDevices     redDown;
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  redDown.mouseButtonDown(MouseButton::RED);
  input.leftButtonDown();
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, redDown));
}

- (void)testPressesYellowWithTheLeftButtonWhileOptionIsDownAndReleasesYellowEvenIfOptionIsReleasedFirst {
  const InputDevices idle;
  InputDevices       yellowDown;
  InputDevices       devices;
  PacedInput         paced(&devices);
  RoomOfOneFake      room(&paced);
  InputDevices_iOS   input(room.focus(), room.lock());
  yellowDown.mouseButtonDown(MouseButton::YELLOW);
  XCTAssertFalse(input.keyDown(UIKeyboardHIDUsageKeyboardLeftAlt));
  input.leftButtonDown();
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, yellowDown));
  [self holdOn:&paced];
  XCTAssertFalse(input.keyUp(UIKeyboardHIDUsageKeyboardLeftAlt));
  input.leftButtonUp();
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, idle));
}

- (void)holdOn:(PacedInput*)paced {
  paced->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
}

@end
