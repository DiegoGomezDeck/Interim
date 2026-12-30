package com.consultar.interim.javadesktop;

import static java.awt.event.InputEvent.*;
import static java.awt.event.MouseEvent.*;
import static org.junit.jupiter.api.Assertions.*;

import java.awt.event.*;
import java.util.*;
import javax.swing.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.room.*;

class RoomWheel_JavaDesktopTest {

   private static final int  X            = 40;
   private static final int  Y            = 30;
   private static final int  NO_MODIFIERS = 0;
   private static final int  TOWARDS_YOU  = 1;
   private static final int  AWAY         = -1;
   private static final long REST         = 1000;

   private static final class ZoomSpy implements RoomZoom_JavaDesktop {

      final List<String> turns = new ArrayList<>();

      @Override
      public void turn(final PinchTurn turn, final int x, final int y) {
         turns.add(turn + " " + x + "," + y);
      }

   }

   private final ZoomSpy               zoom  = new ZoomSpy();
   private final RoomWheel_JavaDesktop wheel = new RoomWheel_JavaDesktop(zoom);
   private final JPanel                room  = new JPanel();

   private void turnAt(final long millis, final int modifiers, final double rotation) {
      wheel.mouseWheelMoved(new MouseWheelEvent(room, MOUSE_WHEEL, millis, modifiers, X, Y, X, Y, 0, false, MouseWheelEvent.WHEEL_UNIT_SCROLL, 1, (int) Math.signum(rotation), rotation));
   }

   @Test
   void withControlANotchAwaySpreadsTheRoomAndOneTowardsYouPinchesItAsTheWebsTrackpad() {
      turnAt(REST, CTRL_DOWN_MASK, AWAY);
      turnAt(REST * 2, CTRL_DOWN_MASK, TOWARDS_YOU);
      assertEquals(List.of("APART 40,30", "TOGETHER 40,30"), zoom.turns);
   }

   @Test
   void aGestureTurnsTheRoomOnceUntilTheWheelRests() {
      turnAt(REST, CTRL_DOWN_MASK, AWAY);
      turnAt(REST + 10, CTRL_DOWN_MASK, AWAY);
      turnAt(REST + 20, CTRL_DOWN_MASK, AWAY);
      assertEquals(List.of("APART 40,30"), zoom.turns);
   }

   @Test
   void smallTurnsOfATrackpadAddUpToOne() {
      for (int step = 1; step <= 10; step++) {
         turnAt(REST + step, CTRL_DOWN_MASK, -0.02);
      }
      assertEquals(List.of("APART 40,30"), zoom.turns);
   }

   @Test
   void withoutControlTheWheelLeavesTheRoomAsItIsAsOnTheWeb() {
      turnAt(REST, NO_MODIFIERS, AWAY);
      assertEquals(List.of(), zoom.turns);
   }

}
