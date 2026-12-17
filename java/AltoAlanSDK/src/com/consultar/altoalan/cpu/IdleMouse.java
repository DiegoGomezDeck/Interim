package com.consultar.altoalan.cpu;

public class IdleMouse implements Mouse {

   private static final int NO_MOTION = 0;

   @Override
   public int readMouse() {
      return IdleMouse.NO_MOTION;
   }

   public void dispose() {
   }

}
