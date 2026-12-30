package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.event.*;
import com.consultar.interim.host.room.*;

public class PointerCapture_JavaDesktop extends MouseAdapter {

   static final int MOVES_BEFORE_A_CENTRING_IS_CHECKED = 16;

   private final RoomInput                _input;
   private final ModifierKeys_JavaDesktop _keys;
   private final PointerWarp_JavaDesktop  _warp;
   private final PointerState_JavaDesktop _released = new ReleasedPointer_JavaDesktop();
   private final PointerState_JavaDesktop _captured = new CapturedPointer_JavaDesktop();
   private PointerState_JavaDesktop       _state    = _released;
   private int                            _lastX;
   private int                            _lastY;
   private boolean                        _centring;
   private boolean                        _centringCanFail;
   private int                            _movesWhileCentring;

   public PointerCapture_JavaDesktop(final RoomInput input, final ModifierKeys_JavaDesktop keys, final PointerWarp_JavaDesktop warp) {
      _input = input;
      _keys  = keys;
      _warp  = warp;
   }

   void capture(final int x, final int y) {
      _warp.capture();
      _state    = _captured;
      _lastX    = x;
      _lastY    = y;
      startCentring();
   }

   void release() {
      _warp.release();
      _state = _released;
   }

   void buttonDown(final int button) {
      _input.buttonDown(roomButtonOf(button));
   }

   void buttonUp(final int button) {
      _input.buttonUp(roomButtonOf(button));
   }

   private static int roomButtonOf(final int button) {
      return button - MouseEvent.BUTTON1;
   }

   void moveTo(final int x, final int y) {
      if (_centring) {
         followTheCentringTo(x, y);
      }
      passTheMoveTo(x, y);
      if (!isWatchingACentring() && isFarFromTheCentre(x, y)) {
         centre();
      }
   }

   private boolean isWatchingACentring() {
      return _centring && _centringCanFail;
   }

   private void followTheCentringTo(final int x, final int y) {
      if (isNearerTheCentreThanTheLastMove(x, y)) {
         landedInTheCentre();
      }
      else if (++_movesWhileCentring == MOVES_BEFORE_A_CENTRING_IS_CHECKED) {
         noMoveShowedTheCentring();
      }
   }

   private void noMoveShowedTheCentring() {
      _movesWhileCentring = 0;
      if (!_centringCanFail) {
         _centring = false;
      }
      else if (isFarFromTheCentre(_warp.pointer())) {
         _warp.centringFailed();
         _centring = false;
      }
   }

   private boolean isNearerTheCentreThanTheLastMove(final int x, final int y) {
      return squaredDistance(x - _warp.centreX(), y - _warp.centreY()) <= squaredDistance(x - _lastX, y - _lastY);
   }

   private static int squaredDistance(final int dx, final int dy) {
      return (dx * dx) + (dy * dy);
   }

   private void landedInTheCentre() {
      _lastX    = _warp.centreX();
      _lastY    = _warp.centreY();
      _centring = false;
   }

   private void passTheMoveTo(final int x, final int y) {
      final int dx = x - _lastX;
      final int dy = y - _lastY;
      _lastX = x;
      _lastY = y;
      if ((dx != 0) || (dy != 0)) {
         _input.mouseMoved(dx, dy);
      }
   }

   private boolean isFarFromTheCentre(final Point pointer) {
      return isFarFromTheCentre(pointer.x, pointer.y);
   }

   private boolean isFarFromTheCentre(final int x, final int y) {
      return (Math.abs(x - _warp.centreX()) > (_warp.centreX() / 2)) || (Math.abs(y - _warp.centreY()) > (_warp.centreY() / 2));
   }

   private void centre() {
      _warp.centre();
      startCentring();
   }

   private void startCentring() {
      _centring           = true;
      _centringCanFail    = isFarFromTheCentre(_lastX, _lastY);
      _movesWhileCentring = 0;
   }

   public boolean isCaptured() {
      return _state == _captured;
   }

   public boolean escapePressed() {
      return _state.escapePressed(this);
   }

   public void focusLost() {
      _state.focusLost(this);
      _keys.releaseAll();
   }

   @Override
   public void mousePressed(final MouseEvent event) {
      _keys.reconcileWith(event.getModifiersEx());
      _state.pressed(this, event.getButton(), event.getX(), event.getY());
   }

   @Override
   public void mouseReleased(final MouseEvent event) {
      _keys.reconcileWith(event.getModifiersEx());
      _state.released(this, event.getButton());
   }

   @Override
   public void mouseMoved(final MouseEvent event) {
      _keys.reconcileWith(event.getModifiersEx());
      _state.moved(this, event.getX(), event.getY());
   }

   @Override
   public void mouseDragged(final MouseEvent event) {
      _keys.reconcileWith(event.getModifiersEx());
      _state.moved(this, event.getX(), event.getY());
   }

}
