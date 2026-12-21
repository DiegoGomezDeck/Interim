package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class PastedText {

   public static final int      CAPACITY        = 16384;
   private static final AltoKey SHIFT           = AltoKey.SHIFT_RIGHT;
   private static final int     CARRIAGE_RETURN = 015;
   private static final int     LINE_FEED       = 012;

   private final KeyboardCharacters _characters;
   private AltoKey[]                _keys    = new AltoKey[16384];
   private boolean[]                _shifted = new boolean[16384];
   private RingIndex                _ring;
   private boolean                  _afterCarriageReturn;

   private void addKeystroke(AltoKey key, boolean shifted) {
      final int last = _ring.addSlot();
      _keys[last]    = key;
      _shifted[last] = shifted;
   }

   private void typeFirstOn(InputPacer pacer) {
      final int     first   = _ring.firstSlot();
      final AltoKey key     = _keys[first];
      final boolean shifted = _shifted[first];
      if (shifted) {
         pacer.keyDown(PastedText.SHIFT);
      }
      pacer.keyDown(key);
      pacer.keyUp(key);
      if (shifted) {
         pacer.keyUp(PastedText.SHIFT);
      }
   }

   public PastedText() {
      _characters          = new KeyboardCharacters();
      _ring                = new RingIndex(PastedText.CAPACITY);
      _afterCarriageReturn = false;
   }

   public final boolean isEmpty() {
      return _ring.isEmpty();
   }

   public final void add(int character) {
      final boolean lineFeedAfterCarriageReturn = _afterCarriageReturn && character == PastedText.LINE_FEED;
      _afterCarriageReturn = character == PastedText.CARRIAGE_RETURN;
      if (lineFeedAfterCarriageReturn || _ring.isFull() || !_characters.isTypable(character)) {
         return;
      }
      addKeystroke(_characters.keyOf(character), _characters.isShifted(character));
   }

   public final void typeOn(InputPacer pacer) {
      if (isEmpty() || pacer.hasWaitingChanges() || pacer.isAnyKeyDown()) {
         return;
      }
      typeFirstOn(pacer);
      _ring.removeFirst();
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt(_ring.count());
      for (int index = 0; index < _ring.count(); index++) {
         final int slot = _ring.slot(index);
         writer.writeInt(_keys[slot].getValue());
         writer.writeBool(_shifted[slot]);
      }
      writer.writeBool(_afterCarriageReturn);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _ring.clear();
      final int count = reader.readInt();
      for (int index = 0; index < count; index++) {
         final AltoKey key = AltoKey.forValue(reader.readInt());
         addKeystroke(key, reader.readBool());
      }
      _afterCarriageReturn = reader.readBool();
   }

   public void dispose() {
   }

}
