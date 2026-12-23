package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class UTILIN {

   private static final int   ADDRESS          = 0177030;
   private static final int   WORDS            = 4;
   private static final int   FIRST_KEYSET_BIT = 8;
   private static final int   FIRST_BUTTON_BIT = 13;
   private static final short IDLE             = (short) 0176777;

   private final short _idle;
   private short       _depressed;

   private static short maskOf(int bit) {
      return Word16.shiftRight(Word16.fromInt(Word16.SIGN_BIT), bit);
   }

   private void depress(int bit) {
      _depressed = Word16.fromInt(_depressed & 0xFFFF | UTILIN.maskOf(bit) & 0xFFFF);
   }

   private void raise(int bit) {
      _depressed = Word16.fromInt(_depressed & 0xFFFF & ~(UTILIN.maskOf(bit) & 0xFFFF));
   }

   public static final short ALTO_I_IDLE = (short) 0177777;

   public UTILIN() {
      _idle      = UTILIN.IDLE;
      _depressed = (short) 0;
   }

   public UTILIN(short idle) {
      _idle      = idle;
      _depressed = (short) 0;
   }

   public static boolean isUTILIN(int address) {
      return address >= UTILIN.ADDRESS && address < UTILIN.ADDRESS + UTILIN.WORDS;
   }

   public final short read() {
      return Word16.fromInt(_idle & 0xFFFF & ~(_depressed & 0xFFFF));
   }

   public final void pressButton(MouseButton button) {
      depress(UTILIN.FIRST_BUTTON_BIT + button.getValue());
   }

   public final void releaseButton(MouseButton button) {
      raise(UTILIN.FIRST_BUTTON_BIT + button.getValue());
   }

   public final void pressKeysetKey(KeysetKey key) {
      depress(UTILIN.FIRST_KEYSET_BIT + key.getValue());
   }

   public final void releaseKeysetKey(KeysetKey key) {
      raise(UTILIN.FIRST_KEYSET_BIT + key.getValue());
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeWord("depressed", _depressed);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _depressed = reader.readWord("depressed", _depressed);
   }

   public void dispose() {
   }

}
