package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;

public class InputPacer {

   private static final long HOLD_FIELDS              = 2;
   private static final long MOUSE_BUTTON_HOLD_FIELDS = 6;
   private static final long KEYSET_KEY_HOLD_FIELDS   = 6;
   private static final int  MOUSE_BUTTONS            = 3;
   private static final int  KEYSET_KEYS              = 5;
   public static final long  HOLD_CYCLES              = InputPacer.HOLD_FIELDS * AltoTiming.FIELD_CYCLES;
   public static final long  MOUSE_BUTTON_HOLD_CYCLES = InputPacer.MOUSE_BUTTON_HOLD_FIELDS * AltoTiming.FIELD_CYCLES;
   public static final long  KEYSET_KEY_HOLD_CYCLES   = InputPacer.KEYSET_KEY_HOLD_FIELDS * AltoTiming.FIELD_CYCLES;

   private final InputDevices _devices;
   private InputChanges       _changes;
   private long               _holdCycles;
   private long               _heldCycles;
   private boolean[]          _keysDown         = new boolean[61];
   private boolean[]          _mouseButtonsDown = new boolean[3];
   private boolean[]          _keysetKeysDown   = new boolean[5];

   private boolean isHolding() {
      return _heldCycles < _holdCycles;
   }

   private long firstChangeHoldCycles() {
      if (_changes.isFirstMouseButton()) {
         return InputPacer.MOUSE_BUTTON_HOLD_CYCLES;
      }
      return _changes.isFirstKeysetKey() ? InputPacer.KEYSET_KEY_HOLD_CYCLES : InputPacer.HOLD_CYCLES;
   }

   private void applyFirstChange() {
      _holdCycles = firstChangeHoldCycles();
      _heldCycles = 0;
      _changes.applyFirstTo(_devices);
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
      _holdCycles = InputPacer.HOLD_CYCLES;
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

   public final void releaseAll() {
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         keyUp(AltoKey.forValue(key));
      }
      for (int button = 0; button < InputPacer.MOUSE_BUTTONS; button++) {
         mouseButtonUp(MouseButton.forValue(button));
      }
      for (int key = 0; key < InputPacer.KEYSET_KEYS; key++) {
         keysetKeyUp(KeysetKey.forValue(key));
      }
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

   public final void saveTo(SnapshotWriter writer) {
      _changes.saveTo(writer);
      writer.writeLong(_holdCycles);
      writer.writeLong(_heldCycles);
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         writer.writeBool(_keysDown[key]);
      }
      for (int button = 0; button < InputPacer.MOUSE_BUTTONS; button++) {
         writer.writeBool(_mouseButtonsDown[button]);
      }
      for (int key = 0; key < InputPacer.KEYSET_KEYS; key++) {
         writer.writeBool(_keysetKeysDown[key]);
      }
   }

   public final void restoreFrom(SnapshotReader reader) {
      _changes.restoreFrom(reader);
      _holdCycles = reader.readLong();
      _heldCycles = reader.readLong();
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         _keysDown[key] = reader.readBool();
      }
      for (int button = 0; button < InputPacer.MOUSE_BUTTONS; button++) {
         _mouseButtonsDown[button] = reader.readBool();
      }
      for (int key = 0; key < InputPacer.KEYSET_KEYS; key++) {
         _keysetKeysDown[key] = reader.readBool();
      }
   }

   public void dispose() {
   }

}
