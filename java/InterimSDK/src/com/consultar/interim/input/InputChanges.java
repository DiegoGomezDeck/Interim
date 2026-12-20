package com.consultar.interim.input;

public class InputChanges {

   public static final int CAPACITY = 64;

   private InputChangeKind[] _kinds        = new InputChangeKind[64];
   private AltoKey[]         _keys         = new AltoKey[64];
   private MouseButton[]     _mouseButtons = new MouseButton[64];
   private KeysetKey[]       _keysetKeys   = new KeysetKey[64];
   private boolean[]         _downs        = new boolean[64];
   private RingIndex         _ring;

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

   public InputChanges() {
      _ring = new RingIndex(InputChanges.CAPACITY);
   }

   public final boolean isEmpty() {
      return _ring.isEmpty();
   }

   public final boolean isFull() {
      return _ring.isFull();
   }

   public final boolean isFirstMouseButton() {
      return _kinds[_ring.firstSlot()] == InputChangeKind.MOUSE_BUTTON;
   }

   public final boolean isFirstKeysetKey() {
      return _kinds[_ring.firstSlot()] == InputChangeKind.KEYSET_KEY;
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
      if (kind == InputChangeKind.MOUSE_BUTTON) {
         applyMouseButtonTo(devices);
      }
      if (kind == InputChangeKind.KEYSET_KEY) {
         applyKeysetKeyTo(devices);
      }
      _ring.removeFirst();
   }

   public void dispose() {
   }

}
