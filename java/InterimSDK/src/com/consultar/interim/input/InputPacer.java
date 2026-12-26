package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class InputPacer {

   private static final int MOUSE_BUTTONS            = 3;
   private static final int KEYSET_KEYS              = 5;
   public static final long HOLD_CYCLES              = InputChanges.KEY_HOLD_CYCLES;
   public static final long MOUSE_BUTTON_HOLD_CYCLES = InputChanges.MOUSE_BUTTON_HOLD_CYCLES;
   public static final long KEYSET_KEY_HOLD_CYCLES   = InputChanges.KEYSET_KEY_HOLD_CYCLES;

   private final InputDevices _devices;
   private InputChanges       _changes;
   private KeySettling        _keySettling;
   private long               _holdCycles;
   private long               _heldCycles;
   private boolean[]          _keysDown         = new boolean[61];
   private boolean[]          _mouseButtonsDown = new boolean[3];
   private boolean[]          _keysetKeysDown   = new boolean[5];
   private NoInputObserver    _noObserver;
   private InputObserver      _observer;

   private boolean isHolding() {
      return _heldCycles < _holdCycles;
   }

   private void applyFirstChange() {
      _holdCycles = _changes.firstHoldCycles();
      _heldCycles = 0;
      _changes.settleFirstIn(_keySettling);
      _changes.applyFirstTo(_devices);
   }

   private void applyDueChange() {
      if (_changes.isEmpty() || isHolding() || !_changes.isFirstReadyIn(_keySettling)) {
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
      _observer.inputArrived();
      makeRoom();
      _changes.addKey(key, down);
      applyDueChange();
   }

   private void changeMouseButton(MouseButton button, boolean down) {
      if (_mouseButtonsDown[button.getValue()] == down) {
         return;
      }
      _mouseButtonsDown[button.getValue()] = down;
      _observer.inputArrived();
      makeRoom();
      _changes.addMouseButton(button, down);
      applyDueChange();
   }

   private void changeKeysetKey(KeysetKey key, boolean down) {
      if (_keysetKeysDown[key.getValue()] == down) {
         return;
      }
      _keysetKeysDown[key.getValue()] = down;
      _observer.inputArrived();
      makeRoom();
      _changes.addKeysetKey(key, down);
      applyDueChange();
   }

   public InputPacer(InputDevices devices) {
      _devices     = devices;
      _changes     = new InputChanges();
      _keySettling = new KeySettling();
      _holdCycles  = InputPacer.HOLD_CYCLES;
      _heldCycles  = InputPacer.HOLD_CYCLES;
      _noObserver  = new NoInputObserver();
      _observer    = _noObserver;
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

   public final void connect(InputObserver observer) {
      _observer = observer;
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

   public final void mouseButtonClicked(MouseButton button) {
      if (_mouseButtonsDown[button.getValue()]) {
         return;
      }
      mouseButtonDown(button);
      mouseButtonUp(button);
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
      final long heldCycles = _heldCycles + cycles;
      _heldCycles = heldCycles < _holdCycles ? heldCycles : _holdCycles;
      _keySettling.elapse(cycles);
      applyDueChange();
   }

   public final boolean hasWaitingChanges() {
      return !_changes.isEmpty();
   }

   public final boolean isAtRest() {
      return _changes.isEmpty() && !isHolding() && _keySettling.isAtRest();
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
      writer.openSection("changes");
      _changes.saveTo(writer);
      writer.closeSection();
      writer.openSection("key settling");
      _keySettling.saveTo(writer);
      writer.closeSection();
      writer.writeLong("holdCycles", _holdCycles);
      writer.writeLong("heldCycles", _heldCycles);
      writer.openBlock("keysDown");
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         writer.appendBool(_keysDown[key]);
      }
      writer.closeBlock();
      writer.openBlock("mouseButtonsDown");
      for (int button = 0; button < InputPacer.MOUSE_BUTTONS; button++) {
         writer.appendBool(_mouseButtonsDown[button]);
      }
      writer.closeBlock();
      writer.openBlock("keysetKeysDown");
      for (int key = 0; key < InputPacer.KEYSET_KEYS; key++) {
         writer.appendBool(_keysetKeysDown[key]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("changes");
      _changes.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("key settling");
      _keySettling.restoreFrom(reader);
      reader.closeSection();
      _holdCycles = reader.readLong("holdCycles", _holdCycles);
      _heldCycles = reader.readLong("heldCycles", _heldCycles);
      reader.openBlock("keysDown", Keyboard.KEY_COUNT);
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         _keysDown[key] = reader.nextBool(_keysDown[key]);
      }
      reader.closeBlock();
      reader.openBlock("mouseButtonsDown", InputPacer.MOUSE_BUTTONS);
      for (int button = 0; button < InputPacer.MOUSE_BUTTONS; button++) {
         _mouseButtonsDown[button] = reader.nextBool(_mouseButtonsDown[button]);
      }
      reader.closeBlock();
      reader.openBlock("keysetKeysDown", InputPacer.KEYSET_KEYS);
      for (int key = 0; key < InputPacer.KEYSET_KEYS; key++) {
         _keysetKeysDown[key] = reader.nextBool(_keysetKeysDown[key]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
