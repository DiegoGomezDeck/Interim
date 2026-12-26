#import "InputDevices_iOS.hpp"
#import "InputDevicesComparison.hpp"
#import "PacedInputMachineFake.hpp"
#import "RoomLockSpy.hpp"
#import "RoomOfOneFake.hpp"

#import <UIKit/UIKit.h>
#import <XCTest/XCTest.h>

#include "audio/NoAudioSink.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "room/NoRoomLock.hpp"
#include "room/RoomFocus.hpp"

@interface InputDevices_iOSTests : XCTestCase
@end

@implementation InputDevices_iOSTests

- (void)testHoldsAnAltoKeyDownUntilItsUsageIsReleased {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardA));
  XCTAssertTrue(paced.pacer()->isAnyKeyDown());
  XCTAssertTrue(input.keyUp(UIKeyboardHIDUsageKeyboardA));
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
}

- (void)testHoldsAnAltoKeyItsListenerIsToldIsDownUntilItIsToldItIsUp {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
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
  InputDevices_iOS input(room.focus(), room.lock());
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
  InputDevices_iOS input(room.focus(), room.lock());
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardF5));
  XCTAssertTrue(input.keyUp(UIKeyboardHIDUsageKeyboardF5));
}

- (void)testLeavesTheKeysTheAltoLacksToTheSystem {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  XCTAssertFalse(input.keyDown(UIKeyboardHIDUsageKeyboardLeftGUI));
  XCTAssertFalse(input.keyUp(UIKeyboardHIDUsageKeyboardLeftGUI));
}

- (void)testLeavesTheKeysPressedWhileCommandIsHeldToTheSystemForItsShortcuts {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  input.keyDown(UIKeyboardHIDUsageKeyboardRightGUI);
  XCTAssertFalse(input.keyDown(UIKeyboardHIDUsageKeyboardV));
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
  input.keyUp(UIKeyboardHIDUsageKeyboardRightGUI);
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardV));
}

- (void)testReleasesTheKeysAndButtonsHeldAtOnce {
  InputDevices     devices;
  InputDevices     allUp;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  input.mouseButtonDown(MouseButton::RED);
  input.keyDown(UIKeyboardHIDUsageKeyboardA);
  input.releaseAll();
  XCTAssertFalse(paced.pacer()->isAnyKeyDown());
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  paced.elapse((int) KeySettling::SETTLED_CYCLES);
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, allUp));
}

- (void)testForgetsTheCommandAndTheOptionHeldWhenItReleasesAll {
  InputDevices     devices;
  InputDevices     redDown;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
  redDown.mouseButtonDown(MouseButton::RED);
  input.keyDown(UIKeyboardHIDUsageKeyboardLeftGUI);
  input.keyDown(UIKeyboardHIDUsageKeyboardLeftAlt);
  input.releaseAll();
  input.leftButtonDown();
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(devices, redDown));
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardA));
}

- (void)testTypesThePastedTextOnTheAltoThroughItsPacer {
  InputDevices     devices;
  InputDevices     expected;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  InputDevices_iOS input(room.focus(), room.lock());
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
  NoRoomLock            lock;
  InputDevices_iOS      input(&focus, &lock);
  focus.focus(1);
  XCTAssertTrue(input.keyDown(UIKeyboardHIDUsageKeyboardA));
  XCTAssertTrue(secondPaced.pacer()->isAnyKeyDown());
  XCTAssertFalse(firstPaced.pacer()->isAnyKeyDown());
}

- (void)testGivesTheFocusedAltoItsKeysButtonsMotionAndPastesWithTheRoomLockedSoTheThreadOfItsLaneStepsItWithNoneHalfMade {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  RoomLockSpy      lock;
  InputDevices_iOS input(room.focus(), &lock);
  input.keyDown(UIKeyboardHIDUsageKeyboardA);
  input.keyUp(UIKeyboardHIDUsageKeyboardA);
  input.leftButtonDown();
  input.leftButtonUp();
  input.mouseMoved(3, 4);
  input.handOverMotion();
  input.paste("a");
  input.releaseAll();
  XCTAssertEqual(lock.locks(), 7);
  XCTAssertFalse(lock.isLocked());
}

@end
