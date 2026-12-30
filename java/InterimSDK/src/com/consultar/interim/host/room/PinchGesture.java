package com.consultar.interim.host.room;

public class PinchGesture {

   private static final double APART_SCALE    = 1.15;
   private static final double TOGETHER_SCALE = 1 / PinchGesture.APART_SCALE;

   private boolean _turned;

   public PinchGesture() {
      _turned = false;
   }

   public final void began() {
      _turned = false;
   }

   public final PinchTurn changed(double scale) {
      if (_turned || (scale < PinchGesture.APART_SCALE && scale > PinchGesture.TOGETHER_SCALE)) {
         return PinchTurn.NONE;
      }
      _turned = true;
      return scale > 1 ? PinchTurn.APART : PinchTurn.TOGETHER;
   }

   public void dispose() {
   }

}
