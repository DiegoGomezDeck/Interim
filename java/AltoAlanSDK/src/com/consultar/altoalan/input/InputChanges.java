package com.consultar.altoalan.input;

public class InputChanges {

   public static final int CAPACITY = 64;

   private InputChangeKind[] _kinds        = new InputChangeKind[64];
   private AltoKey[]         _keys         = new AltoKey[64];
   private MouseButton[]     _mouseButtons = new MouseButton[64];
   private KeysetKey[]       _keysetKeys   = new KeysetKey[64];
   private boolean[]         _downs        = new boolean[64];
   private int               _first;
   private int               _count;

   private int slot(int index) {
      return (_first + index) % InputChanges.CAPACITY;
   }

   private int addSlot(InputChangeKind kind, boolean down) {
      final int last = slot(_count);
      _kinds[last] = kind;
      _downs[last] = down;
      _count++;
      return last;
   }

   private void removeFirst() {
      _first = slot(1);
      _count--;
   }

   private void applyKeyTo(InputDevices devices) {
      if (_downs[_first]) {
         devices.keyDown(_keys[_first]);
         return;
      }
      devices.keyUp(_keys[_first]);
   }

   private void applyMouseButtonTo(InputDevices devices) {
      if (_downs[_first]) {
         devices.mouseButtonDown(_mouseButtons[_first]);
         return;
      }
      devices.mouseButtonUp(_mouseButtons[_first]);
   }

   private void applyKeysetKeyTo(InputDevices devices) {
      if (_downs[_first]) {
         devices.keysetKeyDown(_keysetKeys[_first]);
         return;
      }
      devices.keysetKeyUp(_keysetKeys[_first]);
   }

   public InputChanges() {
      _first = 0;
      _count = 0;
   }

   public final boolean isEmpty() {
      return _count == 0;
   }

   public final boolean isFull() {
      return _count == InputChanges.CAPACITY;
   }

   public final boolean isFirstMouseButton() {
      return _kinds[_first] == InputChangeKind.MOUSE_BUTTON;
   }

   public final boolean isFirstKeysetKey() {
      return _kinds[_first] == InputChangeKind.KEYSET_KEY;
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
      final InputChangeKind kind = _kinds[_first];
      if (kind == InputChangeKind.KEY) {
         applyKeyTo(devices);
      }
      if (kind == InputChangeKind.MOUSE_BUTTON) {
         applyMouseButtonTo(devices);
      }
      if (kind == InputChangeKind.KEYSET_KEY) {
         applyKeysetKeyTo(devices);
      }
      removeFirst();
   }

   public void dispose() {
   }

}
