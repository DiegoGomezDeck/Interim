package com.consultar.interim.javadesktop;

import static com.consultar.interim.javadesktop.PointerWarpSpy.*;
import static java.awt.event.MouseEvent.*;
import static org.junit.jupiter.api.Assertions.*;

import javax.swing.*;
import java.awt.event.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.input.*;

class PointerCapture_JavaDesktopTest {

   private final AltoInputSpy               alto    = new AltoInputSpy();
   private final PointerWarpSpy             warp    = new PointerWarpSpy();
   private final ModifierKeys_JavaDesktop   keys    = new ModifierKeys_JavaDesktop(alto.roomInput);
   private final PointerCapture_JavaDesktop capture = new PointerCapture_JavaDesktop(alto.roomInput, keys, warp);
   private final JPanel                     screen  = new JPanel();

   private MouseEvent eventOf(final int id, final int x, final int y, final int button) {
      return new MouseEvent(screen, id, 0, 0, x, y, 1, false, button);
   }

   private void press(final int button) {
      capture.mousePressed(eventOf(MOUSE_PRESSED, CENTRE_X, CENTRE_Y, button));
   }

   private void release(final int button) {
      capture.mouseReleased(eventOf(MOUSE_RELEASED, CENTRE_X, CENTRE_Y, button));
   }

   private void moveTo(final int x, final int y) {
      capture.mouseMoved(eventOf(MOUSE_MOVED, x, y, NOBUTTON));
   }

   private void captured() {
      press(BUTTON1);
      release(BUTTON1);
   }

   @Test
   void aClickOnTheScreenCapturesThePointerAndIsNotPassedToTheAlto() {
      press(BUTTON1);
      assertTrue(capture.isCaptured());
      assertEquals(1, warp.captures);
      alto.assertButtonsDown();
   }

   @Test
   void movesQueuedBeforeThePointerIsInTheCentreAreMeasuredFromTheClickThatCapturedIt() {
      capture.mousePressed(eventOf(MOUSE_PRESSED, 10, 20, BUTTON1));
      moveTo(12, 21);
      moveTo(CENTRE_X, CENTRE_Y);
      alto.assertMouseMoved(2, 1);
   }

   @Test
   void onceCapturedTheLeftButtonIsRED() {
      captured();
      press(BUTTON1);
      alto.assertButtonsDown(MouseButton.RED);
      release(BUTTON1);
      alto.assertButtonsDown();
   }

   @Test
   void onceCapturedTheMiddleButtonIsYELLOWAndTheRightButtonIsBLUE() {
      captured();
      press(BUTTON2);
      press(BUTTON3);
      alto.assertButtonsDown(MouseButton.YELLOW, MouseButton.BLUE);
      release(BUTTON2);
      release(BUTTON3);
      alto.assertButtonsDown();
   }

   @Test
   void onceCapturedTheLeftButtonWithOptionIsYELLOW() {
      captured();
      alto.roomInput.keyDown(0xE2);
      press(BUTTON1);
      alto.assertButtonsDown(MouseButton.YELLOW);
   }

   @Test
   void onceCapturedTheLeftButtonWithNoOptionDownInTheEventIsREDThoughTheOptionsReleaseNeverCame() {
      captured();
      keys.keyDown(0xE2);
      press(BUTTON1);
      alto.assertButtonsDown(MouseButton.RED);
   }

   @Test
   void aMoveWithNoShiftDownInTheEventLetsGoOfTheShiftTheAltoHolds() {
      keys.keyDown(0xE1);
      moveTo(CENTRE_X + 5, CENTRE_Y);
      alto.assertKeysDown();
   }

   @Test
   void aButtonReleasedWithNoShiftDownInTheEventLetsGoOfTheShiftTheAltoHolds() {
      keys.keyDown(0xE5);
      release(BUTTON1);
      alto.assertKeysDown();
   }

   @Test
   void onceCapturedAPressOfNoneOfTheThreeButtonsIsNotPassed() {
      captured();
      press(NOBUTTON);
      alto.assertButtonsDown();
   }

   @Test
   void aMoveOfAPointerNotCapturedIsNotPassedToTheAlto() {
      moveTo(CENTRE_X + 5, CENTRE_Y);
      assertFalse(alto.roomInput.hasMotion());
      assertEquals(0, warp.centres);
   }

   @Test
   void aMoveNearTheCentrePassesItsDistanceFromTheMoveBeforeAndLeavesThePointerWhereItIs() {
      captured();
      moveTo(CENTRE_X + 3, CENTRE_Y - 2);
      moveTo(CENTRE_X + 9, CENTRE_Y - 6);
      alto.assertMouseMoved(9, -6);
      assertEquals(0, warp.centres);
   }

   @Test
   void aMoveFartherThanAQuarterOfTheScreenFromTheCentrePutsThePointerBackInTheCentreOnce() {
      captured();
      moveTo(CENTRE_X + (CENTRE_X / 2) + 1, CENTRE_Y);
      moveTo(CENTRE_X + (CENTRE_X / 2) + 9, CENTRE_Y);
      assertEquals(1, warp.centres);
   }

   @Test
   void aMoveFartherThanAQuarterOfTheScreenUpOrDownPutsThePointerBackInTheCentre() {
      captured();
      moveTo(CENTRE_X, CENTRE_Y - (CENTRE_Y / 2) - 1);
      assertEquals(1, warp.centres);
   }

   @Test
   void aMoveNearTheCentreAfterThePointerIsBackInTheCentreCanPutItBackAgain() {
      captured();
      moveTo(CENTRE_X + (CENTRE_X / 2) + 1, CENTRE_Y);
      moveTo(CENTRE_X, CENTRE_Y);
      moveTo(CENTRE_X - (CENTRE_X / 2) - 1, CENTRE_Y);
      assertEquals(2, warp.centres);
   }

   @Test
   void aCentringThatNoMoveShowsIsSaidToHaveFailedAndIsTriedAgain() {
      captured();
      final int far = CENTRE_X + (CENTRE_X / 2) + 1;
      moveTo(far, CENTRE_Y);
      warp.pointerAt(far + PointerCapture_JavaDesktop.MOVES_BEFORE_A_CENTRING_IS_CHECKED, CENTRE_Y);
      for (int move = 1; move <= PointerCapture_JavaDesktop.MOVES_BEFORE_A_CENTRING_IS_CHECKED; move++) {
         moveTo(far + move, CENTRE_Y);
      }
      assertEquals(1, warp.failures);
      assertEquals(2, warp.centres);
      alto.assertMouseMoved((far + PointerCapture_JavaDesktop.MOVES_BEFORE_A_CENTRING_IS_CHECKED) - CENTRE_X, 0);
   }

   @Test
   void aCentringWhoseMovesAreStillQueuedWhenThePointerIsAlreadyInTheCentreHasNotFailedAndItsLandingIsMeasuredFromTheCentre() {
      captured();
      final int far    = CENTRE_X + (CENTRE_X / 2) + 1;
      final int queued = 2 * PointerCapture_JavaDesktop.MOVES_BEFORE_A_CENTRING_IS_CHECKED;
      moveTo(far, CENTRE_Y);
      for (int move = 1; move <= queued; move++) {
         moveTo(far + move, CENTRE_Y);
      }
      moveTo(CENTRE_X + 5, CENTRE_Y);
      assertEquals(0, warp.failures);
      assertEquals(1, warp.centres);
      alto.assertMouseMoved(((far + queued) - CENTRE_X) + 5, 0);
   }

   @Test
   void aCaptureNearTheCentreThatNoMoveShowsIsNotSaidToHaveFailed() {
      capture.mousePressed(eventOf(MOUSE_PRESSED, CENTRE_X + 30, CENTRE_Y + 20, BUTTON1));
      warp.pointerAt(CENTRE_X + 180, CENTRE_Y + 20);
      for (int move = 1; move <= PointerCapture_JavaDesktop.MOVES_BEFORE_A_CENTRING_IS_CHECKED; move++) {
         moveTo(CENTRE_X + 20 + (10 * move), CENTRE_Y + 20);
      }
      assertEquals(0, warp.failures);
      alto.assertMouseMoved(150, 0);
   }

   @Test
   void aCaptureNearTheCentreLetsAMoveFarFromTheCentrePutThePointerBack() {
      capture.mousePressed(eventOf(MOUSE_PRESSED, CENTRE_X + 30, CENTRE_Y + 20, BUTTON1));
      moveTo(CENTRE_X + (CENTRE_X / 2) + 1, CENTRE_Y + 20);
      assertEquals(1, warp.centres);
   }

   @Test
   void aCentringThatAMoveShowsHasNotFailed() {
      captured();
      moveTo(CENTRE_X + (CENTRE_X / 2) + 1, CENTRE_Y);
      for (int move = 1; move <= PointerCapture_JavaDesktop.MOVES_BEFORE_A_CENTRING_IS_CHECKED; move++) {
         moveTo(CENTRE_X, CENTRE_Y + move);
      }
      assertEquals(0, warp.failures);
   }

   @Test
   void aDraggedPointerMovesAsAMovedOne() {
      captured();
      capture.mouseDragged(eventOf(MOUSE_DRAGGED, CENTRE_X, CENTRE_Y + 1, NOBUTTON));
      alto.assertMouseMoved(0, 1);
   }

   @Test
   void aMoveBackToWhereThePointerWasCancelsTheMoveAwayFromIt() {
      captured();
      moveTo(CENTRE_X + 3, CENTRE_Y + 7);
      moveTo(CENTRE_X, CENTRE_Y);
      assertFalse(alto.roomInput.hasMotion());
   }

   @Test
   void movesQueuedBeforeThePointerIsBackInTheCentreAreMeasuredFromTheMoveBeforeThemNotFromTheCentre() {
      captured();
      moveTo(CENTRE_X + 160, CENTRE_Y);
      moveTo(CENTRE_X + 170, CENTRE_Y);
      moveTo(CENTRE_X + 180, CENTRE_Y);
      moveTo(CENTRE_X, CENTRE_Y);
      moveTo(CENTRE_X + 5, CENTRE_Y);
      alto.assertMouseMoved(185, 0);
   }

   @Test
   void theMoveToTheCentreThatPuttingThePointerBackMakesPassesNothing() {
      captured();
      moveTo(CENTRE_X, CENTRE_Y);
      assertFalse(alto.roomInput.hasMotion());
      assertEquals(0, warp.centres);
   }

   @Test
   void escapeReleasesTheCapturedPointerAndSaysItTookTheKey() {
      captured();
      assertTrue(capture.escapePressed());
      assertFalse(capture.isCaptured());
      assertEquals(1, warp.releases);
   }

   @Test
   void escapeIsLeftForTheAltoWhenThePointerIsNotCaptured() {
      assertFalse(capture.escapePressed());
      assertEquals(0, warp.releases);
   }

   @Test
   void aButtonPressedBeforeEscapeIsReleasedInTheAltoWhenItIsReleased() {
      captured();
      press(BUTTON3);
      capture.escapePressed();
      release(BUTTON3);
      alto.assertButtonsDown();
   }

   @Test
   void losingTheFocusReleasesThePointerAndEverythingHeldDownInTheAlto() {
      captured();
      press(BUTTON1);
      alto.roomInput.keyDown(0x04);
      capture.focusLost();
      assertFalse(capture.isCaptured());
      assertEquals(1, warp.releases);
      alto.assertButtonsDown();
      alto.assertKeysDown();
   }

   @Test
   void losingTheFocusOfAPointerNotCapturedPutsTheHostPointerAsItIs() {
      capture.focusLost();
      assertEquals(0, warp.releases);
   }

}
