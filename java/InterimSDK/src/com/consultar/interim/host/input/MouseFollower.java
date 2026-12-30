package com.consultar.interim.host.input;

import com.consultar.interim.input.PacedInput;

public class MouseFollower {

   private static final int SETTLED_FRAMES = 2;

   private final MouseLocation _location;
   private final PacedInput    _input;
   private boolean             _isFollowing;
   private int                 _targetX;
   private int                 _targetY;
   private boolean             _hasMoved;
   private int                 _moveFromX;
   private int                 _moveFromY;
   private int                 _moveToX;
   private int                 _moveToY;
   private int                 _lastX;
   private int                 _lastY;
   private int                 _stillFrames;

   private void countStillFrames() {
      _stillFrames = isAt(_lastX, _lastY) ? _stillFrames + 1 : 0;
      _lastX       = _location.x();
      _lastY       = _location.y();
   }

   private boolean isAt(int x, int y) {
      return _location.x() == x && _location.y() == y;
   }

   private boolean isMoveTaken() {
      return !_hasMoved || isAt(_moveToX, _moveToY) || _stillFrames >= MouseFollower.SETTLED_FRAMES;
   }

   private boolean isKeptFromTarget() {
      return _hasMoved && isAt(_moveFromX, _moveFromY) && _moveToX == _targetX && _moveToY == _targetY;
   }

   private void moveToTarget() {
      _moveFromX   = _location.x();
      _moveFromY   = _location.y();
      _moveToX     = _targetX;
      _moveToY     = _targetY;
      _hasMoved    = true;
      _stillFrames = 0;
      _input.mouseMoved(_moveToX - _moveFromX, _moveToY - _moveFromY);
   }

   public MouseFollower(MouseLocation location, PacedInput input) {
      _location    = location;
      _input       = input;
      _isFollowing = false;
      _targetX     = 0;
      _targetY     = 0;
      _hasMoved    = false;
      _moveFromX   = 0;
      _moveFromY   = 0;
      _moveToX     = 0;
      _moveToY     = 0;
      _lastX       = 0;
      _lastY       = 0;
      _stillFrames = 0;
   }

   public final void follow(int x, int y) {
      _targetX     = x;
      _targetY     = y;
      _isFollowing = true;
   }

   public final void stop() {
      _isFollowing = false;
      _hasMoved    = false;
   }

   public final void step() {
      countStillFrames();
      if (!_isFollowing || !isMoveTaken()) {
         return;
      }
      if (isAt(_targetX, _targetY) || isKeptFromTarget()) {
         stop();
         return;
      }
      moveToTarget();
   }

   public void dispose() {
   }

}
