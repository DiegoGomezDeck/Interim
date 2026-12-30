package com.consultar.interim.javadesktop;

import static java.awt.event.KeyEvent.*;
import static org.junit.jupiter.api.Assertions.*;

import javax.swing.*;
import java.awt.event.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.input.*;

class KeyboardInput_JavaDesktopTest {

   private final AltoInputSpy               alto     = new AltoInputSpy();
   private final PointerWarpSpy             warp     = new PointerWarpSpy();
   private final ModifierKeys_JavaDesktop   keys     = new ModifierKeys_JavaDesktop(alto.roomInput);
   private final PointerCapture_JavaDesktop capture  = new PointerCapture_JavaDesktop(alto.roomInput, keys, warp);
   private final KeyboardInput_JavaDesktop  keyboard = new KeyboardInput_JavaDesktop(keys, capture);
   private final JPanel                     screen   = new JPanel();

   private static final int NO_MODIFIERS = 0;
   private static final int TYPINGS      = 1000;

   private KeyEvent eventOf(final int id, final int keyCode, final int location, final int modifiers) {
      return new KeyEvent(screen, id, 0, modifiers, keyCode, CHAR_UNDEFINED, location);
   }

   private KeyEvent pressed(final int keyCode, final int location, final int modifiers) {
      final KeyEvent event = eventOf(KEY_PRESSED, keyCode, location, modifiers);
      keyboard.keyPressed(event);
      return event;
   }

   private KeyEvent pressed(final int keyCode, final int location) {
      return pressed(keyCode, location, NO_MODIFIERS);
   }

   private KeyEvent pressed(final int keyCode) {
      return pressed(keyCode, KEY_LOCATION_STANDARD);
   }

   private KeyEvent released(final int keyCode, final int location, final int modifiers) {
      final KeyEvent event = eventOf(KEY_RELEASED, keyCode, location, modifiers);
      keyboard.keyReleased(event);
      return event;
   }

   private KeyEvent released(final int keyCode) {
      return released(keyCode, KEY_LOCATION_STANDARD, NO_MODIFIERS);
   }

   private KeyEvent macChangedAModifierOnAnUnknownSide(final int modifiers) {
      return pressed(VK_UNDEFINED, KEY_LOCATION_UNKNOWN, modifiers);
   }

   private void captured() {
      capture.mousePressed(new MouseEvent(screen, MouseEvent.MOUSE_PRESSED, 0, 0, 0, 0, 1, false, MouseEvent.BUTTON1));
   }

   @Test
   void aKeyPressedIsTheAltoKeyInItsPlaceDownAndTheAltoTakesTheEvent() {
      assertTrue(pressed(VK_A).isConsumed());
      alto.assertKeysDown(AltoKey.A);
   }

   @Test
   void aKeyReleasedIsTheAltoKeyUpAndTheAltoTakesTheEvent() {
      pressed(VK_A);
      assertTrue(released(VK_A).isConsumed());
      alto.assertKeysDown();
   }

   @Test
   void theLeftShiftIsTheLeftShiftOfTheAlto() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT);
      alto.assertKeysDown(AltoKey.SHIFT_LEFT);
   }

   @Test
   void aKeyTheAltoHasNotIsLeftForTheHost() {
      assertFalse(pressed(VK_F12).isConsumed());
      assertFalse(released(VK_F12).isConsumed());
      alto.assertKeysDown();
   }

   @Test
   void escapeIsTheESCKeyWhileThePointerIsFree() {
      assertTrue(pressed(VK_ESCAPE).isConsumed());
      alto.assertKeysDown(AltoKey.ESC);
   }

   @Test
   void escapeReleasesTheCapturedPointerAndIsNotTyped() {
      captured();
      assertTrue(pressed(VK_ESCAPE).isConsumed());
      assertFalse(capture.isCaptured());
      alto.assertKeysDown();
   }

   @Test
   void aKeyPressedWithCommandHeldIsLeftForTheHost() {
      pressed(VK_META, KEY_LOCATION_LEFT, META_DOWN_MASK);
      assertFalse(pressed(VK_V, KEY_LOCATION_STANDARD, META_DOWN_MASK).isConsumed());
      alto.assertKeysDown();
   }

   @Test
   void aKeyPressedWithNoShiftDownInTheEventLetsGoOfTheShiftTheAltoHolds() {
      pressed(VK_SHIFT, KEY_LOCATION_RIGHT, SHIFT_DOWN_MASK);
      pressed(VK_A);
      alto.assertKeysDown(AltoKey.A);
   }

   @Test
   void aKeyReleasedWithNoShiftDownInTheEventLetsGoOfTheShiftTheAltoHolds() {
      pressed(VK_A);
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      released(VK_A);
      alto.assertKeysDown();
   }

   @Test
   void aKeyPressedWithNoCommandDownInTheEventGoesToTheAltoAgain() {
      pressed(VK_META, KEY_LOCATION_LEFT, META_DOWN_MASK);
      assertTrue(pressed(VK_V).isConsumed());
      alto.assertKeysDown(AltoKey.V);
   }

   @Test
   void theRightShiftPressedWhileTheLeftIsDownLeavesBothDownThoughX11SaysNoShiftIsDown() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      pressed(VK_SHIFT, KEY_LOCATION_RIGHT, NO_MODIFIERS);
      alto.assertKeysDown(AltoKey.SHIFT_LEFT, AltoKey.SHIFT_RIGHT);
   }

   @Test
   void theLeftShiftReleasedWhileTheRightIsDownLeavesTheRightDownThoughX11SaysNoShiftIsDown() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      pressed(VK_SHIFT, KEY_LOCATION_RIGHT, NO_MODIFIERS);
      released(VK_SHIFT, KEY_LOCATION_LEFT, NO_MODIFIERS);
      alto.assertKeysDown(AltoKey.SHIFT_RIGHT);
   }

   @Test
   void theControlPressedWhileAShiftIsDownLeavesTheShiftDown() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      pressed(VK_CONTROL, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      alto.assertKeysDown(AltoKey.SHIFT_LEFT, AltoKey.CTRL);
   }

   @Test
   void theLeftShiftLetGoWhileTheRightWasDownIsUpWhenTheMacReleasesTheRightShift() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      released(VK_SHIFT, KEY_LOCATION_RIGHT, NO_MODIFIERS);
      alto.assertKeysDown();
   }

   @Test
   void theRightShiftLetGoWhileTheLeftWasDownIsUpWhenTheMacReleasesTheLeftShift() {
      pressed(VK_SHIFT, KEY_LOCATION_RIGHT, SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      released(VK_SHIFT, KEY_LOCATION_LEFT, NO_MODIFIERS);
      alto.assertKeysDown();
   }

   @Test
   void theRightShiftPressedWhileTheLeftIsDownIsDownTooThoughTheMacDoesNotSayWhichSideItWas() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      assertTrue(macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK).isConsumed());
      alto.assertKeysDown(AltoKey.SHIFT_LEFT, AltoKey.SHIFT_RIGHT);
   }

   @Test
   void theLeftShiftPressedWhileTheRightIsDownIsDownTooThoughTheMacDoesNotSayWhichSideItWas() {
      pressed(VK_SHIFT, KEY_LOCATION_RIGHT, SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      alto.assertKeysDown(AltoKey.SHIFT_LEFT, AltoKey.SHIFT_RIGHT);
   }

   @Test
   void aShiftLetGoWhileBothAreDownLeavesBothDownUntilTheLastOneGoesUp() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      alto.assertKeysDown(AltoKey.SHIFT_LEFT, AltoKey.SHIFT_RIGHT);
   }

   @Test
   void aModifierChangedOnAnUnknownSideWhileTwoKindsOfModifierAreDownPutsNoOtherSideDown() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      pressed(VK_CONTROL, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK | CTRL_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK | CTRL_DOWN_MASK);
      alto.assertKeysDown(AltoKey.SHIFT_LEFT, AltoKey.CTRL);
   }

   @Test
   void aShiftChangedOnAnUnknownSideAfterTheFocusWasLostPutsNoShiftDown() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      capture.focusLost();
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      alto.assertKeysDown();
   }

   @Test
   void aShiftReleasedOnItsSideAfterTheFocusWasLostLetsGoOfThatSideOnly() {
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      macChangedAModifierOnAnUnknownSide(SHIFT_DOWN_MASK);
      capture.focusLost();
      pressed(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      pressed(VK_SHIFT, KEY_LOCATION_RIGHT, SHIFT_DOWN_MASK);
      released(VK_SHIFT, KEY_LOCATION_LEFT, SHIFT_DOWN_MASK);
      alto.assertKeysDown(AltoKey.SHIFT_RIGHT);
   }

   @Test
   void aShiftReleasedOnNoSideLetsGoOfTheShiftTheAltoHolds() {
      pressed(VK_SHIFT, KEY_LOCATION_RIGHT, SHIFT_DOWN_MASK);
      assertTrue(released(VK_SHIFT, KEY_LOCATION_STANDARD, SHIFT_DOWN_MASK).isConsumed());
      alto.assertKeysDown();
   }

   @Test
   void theLeftOptionReleasedLeavesTheRightOptionDown() {
      captured();
      pressed(VK_ALT, KEY_LOCATION_LEFT, ALT_DOWN_MASK);
      pressed(VK_ALT, KEY_LOCATION_RIGHT, ALT_DOWN_MASK);
      released(VK_ALT, KEY_LOCATION_LEFT, ALT_DOWN_MASK);
      capture.mousePressed(new MouseEvent(screen, MouseEvent.MOUSE_PRESSED, 0, ALT_DOWN_MASK, 0, 0, 1, false, MouseEvent.BUTTON1));
      alto.assertButtonsDown(MouseButton.YELLOW);
   }

   private void typeManyTimes(final KeyEvent down, final KeyEvent unknownSide, final KeyEvent up) {
      for (int typing = 0; typing < TYPINGS; typing++) {
         keyboard.keyPressed(down);
         keyboard.keyPressed(unknownSide);
         keyboard.keyReleased(up);
      }
   }

   @Test
   void typingALetterAndAModifierChangedOnAnUnknownSideMakesNoObject() {
      final KeyEvent down        = eventOf(KEY_PRESSED, VK_A, KEY_LOCATION_STANDARD, NO_MODIFIERS);
      final KeyEvent unknownSide = eventOf(KEY_PRESSED, VK_UNDEFINED, KEY_LOCATION_UNKNOWN, SHIFT_DOWN_MASK);
      final KeyEvent up          = eventOf(KEY_RELEASED, VK_A, KEY_LOCATION_STANDARD, NO_MODIFIERS);
      assertTrue(ThreadAllocation.allocatedBytesOf(() -> typeManyTimes(down, unknownSide, up)) < TYPINGS);
   }

}
