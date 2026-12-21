#import "InputDevices_iOS.hpp"
#import "InputDevicesComparison.hpp"
#import "PacedInputMachineFake.hpp"
#import "RoomOfOneFake.hpp"

#import <UIKit/UIKit.h>
#import <XCTest/XCTest.h>

#include "audio/NoAudioSink.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "room/RoomFocus.hpp"

@interface InputDevices_iOSTests : XCTestCase
@end

@implementation InputDevices_iOSTests

- (void)testHoldsAnAltoKeyDownUntilItsUsageIsReleased {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus());
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardA));
  XCTAssertTrue(paced.pacer()->isAnyKeyDown());
  XCTAssertTrue(input.keyUp(UIKeyboardHIDUsageKeyboardA));
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
}

- (void)testHoldsAnAltoKeyItsListenerIsToldIsDownUntilItIsToldItIsUp {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus());
  AltoKeyListener* listener = &input;
  listener->altoKeyDown(AltoKey::BLANK_TOP);
  XCTAssertTrue(paced.pacer()->isAnyKeyDown());
  listener->altoKeyUp(AltoKey::BLANK_TOP);
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
}

- (void)testHoldsAKeysetKeyItsListenerIsToldIsDownUntilItIsToldItIsUp {
  InputDevices     devices;
  InputDevices     keyDown;
  InputDevices     allUp;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus());
  KeysetListener*  listener = &input;
  keyDown.keysetKeyDown(KeysetKey::KEY_2);
  listener->keysetKeyDown(KeysetKey::KEY_2);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, keyDown));
  paced.elapse((int) InputPacer::KEYSET_KEY_HOLD_CYCLES);
  listener->keysetKeyUp(KeysetKey::KEY_2);
  paced.elapse((int) InputPacer::KEYSET_KEY_HOLD_CYCLES);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, allUp));
}

- (void)testTakesTheKeysetKeys {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus());
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardF5));
  XCTAssertTrue(input.keyUp(UIKeyboardHIDUsageKeyboardF5));
}

- (void)testLeavesTheKeysTheAltoLacksToTheSystem {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus());
  XCTAssertFalse(input.keyDown(UIKeyboardHIDUsageKeyboardLeftGUI));
  XCTAssertFalse(input.keyUp(UIKeyboardHIDUsageKeyboardLeftGUI));
}

- (void)testLeavesTheKeysPressedWhileCommandIsHeldToTheSystemForItsShortcuts {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus());
  input.keyDown(UIKeyboardHIDUsageKeyboardRightGUI);
  XCTAssertFalse(input.keyDown(UIKeyboardHIDUsageKeyboardV));
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
  input.keyUp(UIKeyboardHIDUsageKeyboardRightGUI);
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardV));
}

- (void)testTypesThePastedTextOnTheAltoThroughItsPacer {
  InputDevices     devices;
  InputDevices     expected;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus());
  input.paste("a");
  paced.elapse((int) InputPacer::HOLD_CYCLES);
  expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(devices, expected));
}

- (void)testPressesTheAltoKeyOnTheAltoItsRoomFocusesWhenTheKeyComesNotOnTheOneItFocusedWhenTheInputWasMade {
  InputDevices          firstDevices;
  PacedInput            firstPaced(&firstDevices);
  PacedInputMachineFake first(&firstPaced);
  InputDevices          secondDevices;
  PacedInput            secondPaced(&secondDevices);
  PacedInputMachineFake second(&secondPaced);
  NoAudioSink           silence;
  RoomFocus             focus({ &first, &second }, &silence);
  InputDevices_iOS      input(&focus);
  focus.focus(1);
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardA));
  XCTAssertTrue(secondPaced.pacer()->isAnyKeyDown());
  XCTAssertFalse(firstPaced.pacer()->isAnyKeyDown());
}

@end
