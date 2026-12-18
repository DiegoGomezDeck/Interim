package com.consultar.altoalan.input;

import com.consultar.altoalan.timing.Scheduler;

public class InputPacer {

   private static final long NANOSECONDS_PER_SECOND = 1000000000;
   private static final long FIELDS_PER_SECOND      = 60;
   private static final long FIELD_CYCLES           = InputPacer.NANOSECONDS_PER_SECOND / InputPacer.FIELDS_PER_SECOND / Scheduler.CYCLE_NANOSECONDS;
   private static final long HOLD_FIELDS            = 2;
   private static final int  MOUSE_BUTTONS          = 3;
   private static final int  KEYSET_KEYS            = 5;
   public static final long  HOLD_CYCLES            = InputPacer.HOLD_FIELDS * InputPacer.FIELD_CYCLES;

   private final InputDevices _devices;
   private InputChanges       _changes;
   private long               _heldCycles;
   private boolean[]          _keysDown         = new boolean[61];
   private boolean[]          _mouseButtonsDown = new boolean[3];
   private boolean[]          _keysetKeysDown   = new boolean[5];

   private boolean isHolding() {
      return _heldCycles < InputPacer.HOLD_CYCLES;
   }

   private void applyFirstChange() {
      _changes.applyFirstTo(_devices);
      _heldCycles = 0;
   }

   private void applyDueChange() {
      if (_changes.isEmpty() || isHolding()) {
         return;
      }
      applyFirstChange();
   }

   private void makeRoom() {
      if (_changes.isFull()) {
         applyFirstChange();
      }
   }

   private void changeKey(AltoKey key, boolean down) {
      if (_keysDown[key.getValue()] == down) {
         return;
      }
      _keysDown[key.getValue()] = down;
      makeRoom();
      _changes.addKey(key, down);
      applyDueChange();
   }

   private void changeMouseButton(MouseButton button, boolean down) {
      if (_mouseButtonsDown[button.getValue()] == down) {
         return;
      }
      _mouseButtonsDown[button.getValue()] = down;
      makeRoom();
      _changes.addMouseButton(button, down);
      applyDueChange();
   }

   private void changeKeysetKey(KeysetKey key, boolean down) {
      if (_keysetKeysDown[key.getValue()] == down) {
         return;
      }
      _keysetKeysDown[key.getValue()] = down;
      makeRoom();
      _changes.addKeysetKey(key, down);
      applyDueChange();
   }

   public InputPacer(InputDevices devices) {
      _devices    = devices;
      _changes    = new InputChanges();
      _heldCycles = InputPacer.HOLD_CYCLES;
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         _keysDown[key] = false;
      }
      for (int button = 0; button < InputPacer.MOUSE_BUTTONS; button++) {
         _mouseButtonsDown[button] = false;
      }
      for (int key = 0; key < InputPacer.KEYSET_KEYS; key++) {
         _keysetKeysDown[key] = false;
      }
   }

   public final void keyDown(AltoKey key) {
      changeKey(key, true);
   }

   public final void keyUp(AltoKey key) {
      changeKey(key, false);
   }

   public final void mouseButtonDown(MouseButton button) {
      changeMouseButton(button, true);
   }

   public final void mouseButtonUp(MouseButton button) {
      changeMouseButton(button, false);
   }

   public final void keysetKeyDown(KeysetKey key) {
      changeKeysetKey(key, true);
   }

   public final void keysetKeyUp(KeysetKey key) {
      changeKeysetKey(key, false);
   }

   public final void mouseMoved(int dx, int dy) {
      _devices.mouseMoved(dx, dy);
   }

   public final void elapse(int cycles) {
      _heldCycles = _heldCycles + cycles;
      applyDueChange();
   }

   public final boolean hasWaitingChanges() {
      return !_changes.isEmpty();
   }

   public final boolean isAnyKeyDown() {
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         if (_keysDown[key]) {
            return true;
         }
      }
      return false;
   }

   public void dispose() {
   }

}
