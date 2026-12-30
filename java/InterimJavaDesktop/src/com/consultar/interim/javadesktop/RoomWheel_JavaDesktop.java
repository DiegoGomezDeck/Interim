package com.consultar.interim.javadesktop;

import java.awt.event.*;
import com.consultar.interim.host.room.*;

public class RoomWheel_JavaDesktop implements MouseWheelListener {

   private static final double DELTA_OF_A_NOTCH = 100;

   private final RoomZoom_JavaDesktop _zoom;
   private final WheelPinch           _pinch = new WheelPinch();

   public RoomWheel_JavaDesktop(final RoomZoom_JavaDesktop zoom) {
      _zoom = zoom;
   }

   @Override
   public void mouseWheelMoved(final MouseWheelEvent event) {
      if (event.isControlDown()) {
         turn(_pinch.turned(event.getPreciseWheelRotation() * DELTA_OF_A_NOTCH, event.getWhen()), event);
      }
   }

   private void turn(final PinchTurn turn, final MouseWheelEvent event) {
      if (turn != PinchTurn.NONE) {
         _zoom.turn(turn, event.getX(), event.getY());
      }
   }

}
