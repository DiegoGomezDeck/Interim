package com.consultar.interim.javadesktop;

import static com.consultar.interim.javadesktop.PointerWarpSpy.*;
import static java.awt.event.MouseEvent.*;
import static org.junit.jupiter.api.Assertions.*;

import java.awt.event.*;
import java.util.*;
import javax.swing.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.input.*;

class RoomClicks_JavaDesktopTest {

   private static final int ELSEWHERE = 5;

   private static final class TapsSpy implements RoomTaps_JavaDesktop {

      final List<String> taps = new ArrayList<>();

      @Override
      public boolean isOnTheFocusedScreen(final int x, final int y) {
         return (x == CENTRE_X) && (y == CENTRE_Y);
      }

      @Override
      public void tap(final int x, final int y) {
         taps.add(x + "," + y);
      }

   }

   private final AltoInputSpy               alto    = new AltoInputSpy();
   private final PointerWarpSpy             warp    = new PointerWarpSpy();
   private final PointerCapture_JavaDesktop capture = new PointerCapture_JavaDesktop(alto.roomInput, new ModifierKeys_JavaDesktop(alto.roomInput), warp);
   private final TapsSpy                    taps    = new TapsSpy();
   private final RoomClicks_JavaDesktop     clicks  = new RoomClicks_JavaDesktop(taps, capture);
   private final JPanel                     room    = new JPanel();

   private MouseEvent eventOf(final int id, final int x, final int y, final int button) {
      return new MouseEvent(room, id, 0, 0, x, y, 1, false, button);
   }

   private void clickAt(final int x, final int y) {
      clicks.mousePressed(eventOf(MOUSE_PRESSED, x, y, BUTTON1));
      clicks.mouseReleased(eventOf(MOUSE_RELEASED, x, y, BUTTON1));
   }

   @Test
   void aClickOnTheFocusedScreenCapturesThePointer() {
      clickAt(CENTRE_X, CENTRE_Y);
      assertTrue(capture.isCaptured());
      assertEquals(List.of(), taps.taps);
   }

   @Test
   void aClickElsewhereIsATapOnTheRoomThatOnlyFocusesAndReachesNoAlto() {
      clickAt(ELSEWHERE, ELSEWHERE);
      assertFalse(capture.isCaptured());
      assertEquals(List.of("5,5"), taps.taps);
      alto.assertButtonsDown();
      assertFalse(alto.roomInput.hasMotion());
   }

   @Test
   void onceCapturedEveryClickGoesToTheAltoWhereverThePointerIs() {
      clickAt(CENTRE_X, CENTRE_Y);
      clicks.mousePressed(eventOf(MOUSE_PRESSED, ELSEWHERE, ELSEWHERE, BUTTON1));
      alto.assertButtonsDown(MouseButton.RED);
      assertEquals(List.of(), taps.taps);
   }

   @Test
   void movesGoToTheCapture() {
      clickAt(CENTRE_X, CENTRE_Y);
      clicks.mouseMoved(eventOf(MOUSE_MOVED, CENTRE_X + 3, CENTRE_Y + 1, NOBUTTON));
      alto.assertMouseMoved(3, 1);
   }

}
