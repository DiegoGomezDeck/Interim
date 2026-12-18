package com.consultar.altoalan.input;

public class PastedText {

   public static final int      CAPACITY        = 16384;
   private static final AltoKey SHIFT           = AltoKey.SHIFT_RIGHT;
   private static final int     CARRIAGE_RETURN = 015;
   private static final int     LINE_FEED       = 012;

   private final KeyboardCharacters _characters;
   private AltoKey[]                _keys    = new AltoKey[16384];
   private boolean[]                _shifted = new boolean[16384];
   private int                      _first;
   private int                      _count;
   private boolean                  _afterCarriageReturn;

   private int slot(int index) {
      return (_first + index) % PastedText.CAPACITY;
   }

   private boolean isFull() {
      return _count == PastedText.CAPACITY;
   }

   private void addKeystroke(AltoKey key, boolean shifted) {
      final int last = slot(_count);
      _keys[last]    = key;
      _shifted[last] = shifted;
      _count++;
   }

   private void typeFirstOn(InputPacer pacer) {
      final AltoKey key     = _keys[_first];
      final boolean shifted = _shifted[_first];
      if (shifted) {
         pacer.keyDown(PastedText.SHIFT);
      }
      pacer.keyDown(key);
      pacer.keyUp(key);
      if (shifted) {
         pacer.keyUp(PastedText.SHIFT);
      }
   }

   private void removeFirst() {
      _first = slot(1);
      _count--;
   }

   public PastedText() {
      _characters          = new KeyboardCharacters();
      _first               = 0;
      _count               = 0;
      _afterCarriageReturn = false;
   }

   public final boolean isEmpty() {
      return _count == 0;
   }

   public final void add(int character) {
      final boolean lineFeedAfterCarriageReturn = _afterCarriageReturn && character == PastedText.LINE_FEED;
      _afterCarriageReturn = character == PastedText.CARRIAGE_RETURN;
      if (lineFeedAfterCarriageReturn || isFull() || !_characters.isTypable(character)) {
         return;
      }
      addKeystroke(_characters.keyOf(character), _characters.isShifted(character));
   }

   public final void typeOn(InputPacer pacer) {
      if (isEmpty() || pacer.hasWaitingChanges() || pacer.isAnyKeyDown()) {
         return;
      }
      typeFirstOn(pacer);
      removeFirst();
   }

   public void dispose() {
   }

}
