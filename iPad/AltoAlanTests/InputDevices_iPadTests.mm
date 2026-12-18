#import "InputDevices_iPad.hpp"

#import <UIKit/UIKit.h>
#import <XCTest/XCTest.h>

#include "PacedInput.hpp"
#include "input/InputDevices.hpp"

@interface InputDevices_iPadTests : XCTestCase
@end

@implementation InputDevices_iPadTests

- (void)testHoldsAnAltoKeyDownUntilItsUsageIsReleased {
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardA));
  XCTAssertTrue(paced.pacer()->isAnyKeyDown());
  XCTAssertTrue(input.keyUp(UIKeyboardHIDUsageKeyboardA));
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
}

- (void)testHoldsAnAltoKeyItsListenerIsToldIsDownUntilItIsToldItIsUp {
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  AltoKeyListener*  listener = &input;
  listener->altoKeyDown(AltoKey::BLANK_TOP);
  XCTAssertTrue(paced.pacer()->isAnyKeyDown());
  listener->altoKeyUp(AltoKey::BLANK_TOP);
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
}

- (void)testTakesTheKeysetKeys {
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardF5));
  XCTAssertTrue(input.keyUp(UIKeyboardHIDUsageKeyboardF5));
}

- (void)testLeavesTheKeysTheAltoLacksToTheSystem {
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  XCTAssertFalse(input.keyDown(UIKeyboardHIDUsageKeyboardLeftGUI));
  XCTAssertFalse(input.keyUp(UIKeyboardHIDUsageKeyboardLeftGUI));
}

@end
