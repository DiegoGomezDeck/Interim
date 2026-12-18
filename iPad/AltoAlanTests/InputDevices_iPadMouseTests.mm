#import "InputDevices_iPad.hpp"

#import "InputDevicesComparison.hpp"

#import <UIKit/UIKit.h>
#import <XCTest/XCTest.h>

#include "PacedInput.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"

@interface InputDevices_iPadMouseTests : XCTestCase
@end

@implementation InputDevices_iPadMouseTests

- (void)testMovesTheAltoMouse {
  InputDevices      expected;
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  expected.mouseMoved(3, -2);
  input.mouseMoved(3, -2);
  input.handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(&devices) == InputDevicesComparison::motion(&expected));
}

- (void)testCarriesTheFractionsOfAPointToTheNextMove {
  InputDevices      expected;
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  expected.mouseMoved(1, -1);
  input.mouseMoved(0.5, -0.5);
  input.handOverMotion();
  input.mouseMoved(0.5, -0.5);
  input.handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(&devices) == InputDevicesComparison::motion(&expected));
}

- (void)testHandsOverTheMovesOfAFrameAsOneBecauseAMouseSendsThemFasterThanTheAltoTakesThem {
  InputDevices      expected;
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  expected.mouseMoved(5, 3);
  for (int move = 0; move < 5; move++) {
    input.mouseMoved(1, 0.6);
  }
  input.handOverMotion();
  XCTAssertTrue(InputDevicesComparison::motion(&devices) == InputDevicesComparison::motion(&expected));
}

- (void)testPressesAndReleasesAMouseButton {
  const InputDevices idle;
  InputDevices       blueDown;
  InputDevices       devices;
  PacedInput         paced(&devices);
  InputDevices_iPad  input(&paced);
  blueDown.mouseButtonDown(MouseButton::BLUE);
  input.mouseButtonDown(MouseButton::BLUE);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, blueDown));
  [self holdOn:&paced];
  input.mouseButtonUp(MouseButton::BLUE);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, idle));
}

- (void)testPressesRedWithTheLeftButton {
  InputDevices      redDown;
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  redDown.mouseButtonDown(MouseButton::RED);
  input.leftButtonDown();
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, redDown));
}

- (void)testPressesYellowWithTheLeftButtonWhileOptionIsDownAndReleasesYellowEvenIfOptionIsReleasedFirst {
  const InputDevices idle;
  InputDevices       yellowDown;
  InputDevices       devices;
  PacedInput         paced(&devices);
  InputDevices_iPad  input(&paced);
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
