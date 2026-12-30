package com.consultar.interim.javadesktop;

import java.awt.event.*;

public class RoomClicks_JavaDesktop extends MouseAdapter {

   private final RoomTaps_JavaDesktop       _taps;
   private final PointerCapture_JavaDesktop _capture;
   private boolean                          _focusing = false;

   public RoomClicks_JavaDesktop(final RoomTaps_JavaDesktop taps, final PointerCapture_JavaDesktop capture) {
      _taps    = taps;
      _capture = capture;
   }

   private boolean reachesTheAlto(final MouseEvent event) {
      return _capture.isCaptured() || _taps.isOnTheFocusedScreen(event.getX(), event.getY());
   }

   @Override
   public void mousePressed(final MouseEvent event) {
      if (reachesTheAlto(event)) {
         _capture.mousePressed(event);
         return;
      }
      _focusing = true;
      _taps.tap(event.getX(), event.getY());
   }

   @Override
   public void mouseReleased(final MouseEvent event) {
      if (_focusing) {
         _focusing = false;
         return;
      }
      _capture.mouseReleased(event);
   }

   @Override
   public void mouseMoved(final MouseEvent event) {
      _capture.mouseMoved(event);
   }

   @Override
   public void mouseDragged(final MouseEvent event) {
      _capture.mouseDragged(event);
   }

}
