#import "InputDevices_iPad.hpp"
#import "InputDevicesComparison.hpp"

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

- (void)testHoldsAKeysetKeyItsListenerIsToldIsDownUntilItIsToldItIsUp {
  InputDevices      devices;
  InputDevices      keyDown;
  InputDevices      allUp;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  KeysetListener*   listener = &input;
  keyDown.keysetKeyDown(KeysetKey::KEY_2);
  listener->keysetKeyDown(KeysetKey::KEY_2);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, keyDown));
  paced.elapse((int) InputPacer::KEYSET_KEY_HOLD_CYCLES);
  listener->keysetKeyUp(KeysetKey::KEY_2);
  paced.elapse((int) InputPacer::KEYSET_KEY_HOLD_CYCLES);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, allUp));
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

- (void)testLeavesTheKeysPressedWhileCommandIsHeldToTheSystemForItsShortcuts {
  InputDevices      devices;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  input.keyDown(UIKeyboardHIDUsageKeyboardRightGUI);
  XCTAssertFalse(input.keyDown(UIKeyboardHIDUsageKeyboardV));
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
  input.keyUp(UIKeyboardHIDUsageKeyboardRightGUI);
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardV));
}

- (void)testTypesThePastedTextOnTheAltoThroughItsPacer {
  InputDevices      devices;
  InputDevices      expected;
  PacedInput        paced(&devices);
  InputDevices_iPad input(&paced);
  input.paste("a");
  paced.elapse((int) InputPacer::HOLD_CYCLES);
  expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(devices, expected));
}

@end
