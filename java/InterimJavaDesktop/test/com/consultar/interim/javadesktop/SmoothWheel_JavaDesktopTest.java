package com.consultar.interim.javadesktop;

import static java.awt.event.InputEvent.*;
import static java.awt.event.MouseEvent.*;
import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;
import org.junit.jupiter.api.*;

class SmoothWheel_JavaDesktopTest {

   private static final int NO_MODIFIERS = 0;
   private static final int VIEW_HEIGHT  = 100;
   private static final int LONG_HEIGHT  = 1000;

   private final JScrollPane scroll = SmoothWheel_JavaDesktop.on(new JScrollPane(longPage()));

   private static JPanel longPage() {
      final JPanel page = new JPanel();
      page.setPreferredSize(new Dimension(VIEW_HEIGHT / 2, LONG_HEIGHT));
      return page;
   }

   @BeforeEach
   void layOut() {
      scroll.setSize(VIEW_HEIGHT, VIEW_HEIGHT);
      scroll.doLayout();
      scroll.getViewport().doLayout();
   }

   private void turn(final int modifiers, final int amount, final int wholeRotation, final double rotation) {
      scroll.dispatchEvent(new MouseWheelEvent(scroll, MOUSE_WHEEL, 0, modifiers, 0, 0, 0, 0, 0, false, MouseWheelEvent.WHEEL_UNIT_SCROLL, amount, wholeRotation, rotation));
   }

   private void slide(final double rotation) {
      turn(NO_MODIFIERS, 1, (int) Math.round(rotation), rotation);
   }

   private int top() {
      return scroll.getVerticalScrollBar().getValue();
   }

   @Test
   void thePageMovesAsManyPointsAsTheFingersOnTheTrackpad() {
      slide(0.3);
      assertEquals(3, top());
      slide(1.2);
      assertEquals(15, top());
      slide(-0.4);
      assertEquals(11, top());
   }

   @Test
   void movesOfLessThanAPointAddUp() {
      for (int step = 0; step < 4; step++) {
         slide(0.05);
      }
      assertEquals(2, top());
   }

   @Test
   void aNotchOfAWheelMovesTheUnitsThatTheSystemAsksFor() {
      turn(NO_MODIFIERS, 3, 1, 1);
      assertEquals(30, top());
   }

   @Test
   void movingTheFingersSidewaysWhichComesWithShiftLeavesThePageWhereItIs() {
      turn(SHIFT_DOWN_MASK, 1, 2, 2);
      assertEquals(0, top());
   }

   @Test
   void itStopsAtTheEndsOfThePage() {
      slide(-5);
      assertEquals(0, top());
      slide(500);
      assertEquals(LONG_HEIGHT - scroll.getViewport().getHeight(), top());
   }

}
