package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.image.*;
import javax.swing.*;

public class RobotPointerWarp_JavaDesktop implements PointerWarp_JavaDesktop {

   private static final Cursor NO_CURSOR = Toolkit.getDefaultToolkit().createCustomCursor(new BufferedImage(1, 1, BufferedImage.TYPE_INT_ARGB), new Point(0, 0), "no cursor");

   private final JComponent _screen;
   private final Robot      _robot;
   private boolean          _failureTold = false;

   public RobotPointerWarp_JavaDesktop(final JComponent screen) {
      _screen = screen;
      _robot  = robot();
   }

   private static Robot robot() {
      try {
         return new Robot();
      }
      catch (final AWTException noRobot) {
         throw new IllegalStateException("this desktop does not let java.awt.Robot move the pointer", noRobot);
      }
   }

   @Override
   public void capture() {
      _screen.setCursor(NO_CURSOR);
      centre();
   }

   @Override
   public void centre() {
      final Point screen = _screen.getLocationOnScreen();
      _robot.mouseMove(screen.x + centreX(), screen.y + centreY());
   }

   @Override
   public void release() {
      _screen.setCursor(Cursor.getDefaultCursor());
   }

   @Override
   public void centringFailed() {
      if (!_failureTold) {
         System.err.println("java.awt.Robot did not put the pointer back in the centre of the Alto screen. On macOS, allow the Terminal that runs Java under System Settings > Privacy & Security > Accessibility.");
         _failureTold = true;
      }
   }

   @Override
   public Point pointer() {
      final PointerInfo pointer = MouseInfo.getPointerInfo();
      if (pointer == null) {
         return new Point(centreX(), centreY());
      }
      final Point location = pointer.getLocation();
      SwingUtilities.convertPointFromScreen(location, _screen);
      return location;
   }

   @Override
   public int centreX() {
      return _screen.getWidth() / 2;
   }

   @Override
   public int centreY() {
      return _screen.getHeight() / 2;
   }

}
