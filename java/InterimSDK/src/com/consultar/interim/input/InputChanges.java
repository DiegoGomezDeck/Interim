package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.words.RingIndex;
import com.consultar.interim.words.Word16;

public class InputChanges {

   public static final int  CAPACITY                 = 256;
   public static final long KEY_HOLD_CYCLES          = 2 * AltoTiming.FIELD_CYCLES;
   public static final long MOUSE_BUTTON_HOLD_CYCLES = 12 * AltoTiming.FIELD_CYCLES;
   public static final long KEYSET_KEY_HOLD_CYCLES   = 6 * AltoTiming.FIELD_CYCLES;
   private static final int CHANGE_WORDS             = 3;

   private InputChangeKind[] _kinds        = new InputChangeKind[256];
   private AltoKey[]         _keys         = new AltoKey[256];
   private MouseButton[]     _mouseButtons = new MouseButton[256];
   private KeysetKey[]       _keysetKeys   = new KeysetKey[256];
   private boolean[]         _downs        = new boolean[256];
   private RingIndex         _ring;

   private boolean isFirstAKey() {
      return _kinds[_ring.firstSlot()] == InputChangeKind.KEY;
   }

   private int addSlot(InputChangeKind kind, boolean down) {
      final int last = _ring.addSlot();
      _kinds[last] = kind;
      _downs[last] = down;
      return last;
   }

   private void applyKeyTo(InputDevices devices) {
      final int first = _ring.firstSlot();
      if (_downs[first]) {
         devices.keyDown(_keys[first]);
         return;
      }
      devices.keyUp(_keys[first]);
   }

   private void applyMouseButtonTo(InputDevices devices) {
      final int first = _ring.firstSlot();
      if (_downs[first]) {
         devices.mouseButtonDown(_mouseButtons[first]);
         return;
      }
      devices.mouseButtonUp(_mouseButtons[first]);
   }

   private void applyKeysetKeyTo(InputDevices devices) {
      final int first = _ring.firstSlot();
      if (_downs[first]) {
         devices.keysetKeyDown(_keysetKeys[first]);
         return;
      }
      devices.keysetKeyUp(_keysetKeys[first]);
   }

   private int changedAt(int slot) {
      if (_kinds[slot] == InputChangeKind.KEY) {
         return _keys[slot].getValue();
      }
      if (_kinds[slot] == InputChangeKind.MOUSE_BUTTON) {
         return _mouseButtons[slot].getValue();
      }
      return _keysetKeys[slot].getValue();
   }

   private void addChange(InputChangeKind kind, boolean down, int changed) {
      if (kind == InputChangeKind.KEY) {
         addKey(AltoKey.forValue(changed), down);
      }
      else if (kind == InputChangeKind.MOUSE_BUTTON) {
         addMouseButton(MouseButton.forValue(changed), down);
      }
      else {
         addKeysetKey(KeysetKey.forValue(changed), down);
      }
   }

   public InputChanges() {
      _ring = new RingIndex(InputChanges.CAPACITY);
   }

   public final boolean isEmpty() {
      return _ring.isEmpty();
   }

   public final boolean isFull() {
      return _ring.isFull();
   }

   public final long firstHoldCycles() {
      final InputChangeKind kind = _kinds[_ring.firstSlot()];
      if (kind == InputChangeKind.MOUSE_BUTTON) {
         return InputChanges.MOUSE_BUTTON_HOLD_CYCLES;
      }
      return kind == InputChangeKind.KEYSET_KEY ? InputChanges.KEYSET_KEY_HOLD_CYCLES : InputChanges.KEY_HOLD_CYCLES;
   }

   public final boolean isFirstReadyIn(final KeySettling settling) {
      return !isFirstAKey() || settling.isReadyFor(_keys[_ring.firstSlot()]);
   }

   public final void settleFirstIn(KeySettling settling) {
      if (isFirstAKey()) {
         settling.keyChanged(_keys[_ring.firstSlot()]);
      }
   }

   public final void addKey(AltoKey key, boolean down) {
      _keys[addSlot(InputChangeKind.KEY, down)] = key;
   }

   public final void addMouseButton(MouseButton button, boolean down) {
      _mouseButtons[addSlot(InputChangeKind.MOUSE_BUTTON, down)] = button;
   }

   public final void addKeysetKey(KeysetKey key, boolean down) {
      _keysetKeys[addSlot(InputChangeKind.KEYSET_KEY, down)] = key;
   }

   public final void applyFirstTo(InputDevices devices) {
      final InputChangeKind kind = _kinds[_ring.firstSlot()];
      if (kind == InputChangeKind.KEY) {
         applyKeyTo(devices);
      }
      else if (kind == InputChangeKind.MOUSE_BUTTON) {
         applyMouseButtonTo(devices);
      }
      else {
         applyKeysetKeyTo(devices);
      }
      _ring.removeFirst();
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt("count", _ring.count());
      writer.openBlock("changes");
      for (int index = 0; index < _ring.count(); index++) {
         final int slot = _ring.slot(index);
         writer.appendWord(Word16.fromInt(_kinds[slot].getValue()));
         writer.appendBool(_downs[slot]);
         writer.appendWord(Word16.fromInt(changedAt(slot)));
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      if (!reader.has("changes")) {
         return;
      }
      _ring.clear();
      final int count = reader.readInt("count", 0);
      reader.openBlock("changes", InputChanges.CHANGE_WORDS * count);
      for (int index = 0; index < count; index++) {
         final int     kind = reader.nextWord((short) 0) & 0xFFFF;
         final boolean down = reader.nextBool(false);
         addChange(InputChangeKind.forValue(kind), down, reader.nextWord((short) 0) & 0xFFFF);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
