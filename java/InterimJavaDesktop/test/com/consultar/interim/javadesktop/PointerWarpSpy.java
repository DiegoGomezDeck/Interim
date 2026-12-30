package com.consultar.interim.javadesktop;

import java.awt.*;

class PointerWarpSpy implements PointerWarp_JavaDesktop {

   static final int CENTRE_X = 303;
   static final int CENTRE_Y = 404;

   int captures = 0;
   int centres  = 0;
   int releases = 0;
   int failures = 0;
   Point pointer  = new Point(CENTRE_X, CENTRE_Y);

   void pointerAt(final int x, final int y) {
      pointer = new Point(x, y);
   }

   @Override
   public void capture() {
      captures++;
   }

   @Override
   public void centre() {
      centres++;
   }

   @Override
   public void release() {
      releases++;
   }

   @Override
   public void centringFailed() {
      failures++;
   }

   @Override
   public Point pointer() {
      return pointer;
   }

   @Override
   public int centreX() {
      return CENTRE_X;
   }

   @Override
   public int centreY() {
      return CENTRE_Y;
   }

}
