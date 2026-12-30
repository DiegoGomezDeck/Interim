package com.consultar.interim.host.input;

import com.consultar.interim.shared.SharedMath;

public class HostPointer implements Pointer {

   private final MouseLocation _location;
   private final MouseFollower _follower;
   private final int           _maxX;
   private final int           _maxY;
   private boolean             _hasPlace;
   private boolean             _hasYielded;
   private int                 _x;
   private int                 _y;
   private double              _mouseX;
   private double              _mouseY;

   private static double movedAlong(double mouse, int from, int to, int max) {
      if (to > from) {
         return mouse + (to - from) * (max - mouse) / (max - from);
      }
      if (to < from) {
         return mouse * to / from;
      }
      return mouse;
   }

   private void takeMouseBack() {
      _mouseX     = Math.max(0, Math.min(_location.x(), _maxX));
      _mouseY     = Math.max(0, Math.min(_location.y(), _maxY));
      _hasYielded = false;
   }

   private void placeAt(int x, int y) {
      _mouseX   = x;
      _mouseY   = y;
      _hasPlace = true;
   }

   public HostPointer(MouseLocation location, MouseFollower follower, int screenWidth, int screenHeight) {
      _location   = location;
      _follower   = follower;
      _maxX       = screenWidth - 1;
      _maxY       = screenHeight - 1;
      _hasPlace   = false;
      _hasYielded = false;
      _x          = 0;
      _y          = 0;
      _mouseX     = 0;
      _mouseY     = 0;
   }

   @Override
   public void moveTo(int x, int y) {
      if (_hasPlace && x == _x && y == _y) {
         return;
      }
      if (!_hasPlace) {
         placeAt(x, y);
      }
      else {
         if (_hasYielded) {
            takeMouseBack();
         }
         _mouseX = HostPointer.movedAlong(_mouseX, _x, x, _maxX);
         _mouseY = HostPointer.movedAlong(_mouseY, _y, y, _maxY);
      }
      _x = x;
      _y = y;
      _follower.follow(SharedMath.roundToInt(_mouseX), SharedMath.roundToInt(_mouseY));
   }

   @Override
   public void yieldMouse() {
      _hasYielded = true;
      _follower.stop();
   }

   public void dispose() {
   }

}
