package com.consultar.altoalan.input;

import com.consultar.altoalan.cpu.Mouse;

public class MouseMotion implements Mouse {

   private static final int NO_MOTION = 0;
   private static final int Y_MINUS   = 1;
   private static final int Y_PLUS    = 2;
   private static final int X_MINUS   = 3;
   private static final int X_PLUS    = 6;

   private int     _dx;
   private int     _dy;
   private boolean _yTurn;

   private boolean isDiagonal() {
      return _dx != 0 && _dy != 0;
   }

   private int alternateStep() {
      final boolean stepsY = _yTurn;
      _yTurn = !_yTurn;
      return stepsY ? stepY() : stepX();
   }

   private int stepX() {
      if (_dx > 0) {
         _dx--;
         return MouseMotion.X_PLUS;
      }
      _dx++;
      return MouseMotion.X_MINUS;
   }

   private int stepY() {
      if (_dy > 0) {
         _dy--;
         return MouseMotion.Y_PLUS;
      }
      _dy++;
      return MouseMotion.Y_MINUS;
   }

   public MouseMotion() {
      _dx    = 0;
      _dy    = 0;
      _yTurn = false;
   }

   public final void move(int dx, int dy) {
      _dx += dx;
      _dy += dy;
   }

   @Override
   public int readMouse() {
      if (isDiagonal()) {
         return alternateStep();
      }
      if (_dx != 0) {
         return stepX();
      }
      if (_dy != 0) {
         return stepY();
      }
      return MouseMotion.NO_MOTION;
   }

   public void dispose() {
   }

}
