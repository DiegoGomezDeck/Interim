package com.consultar.interim.memory;

import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;

public class HammingCodeTable {

   private static final int BYTES           = 4;
   private static final int BYTE_BITS       = 8;
   private static final int BYTE_VALUES     = 256;
   private static final int BYTE_MASK       = 0377;
   private static final int PARITY_BIT_SIZE = 1;

   private short   _checkBitsOfZero;
   private short[] _checkBitsFlipped = new short[1024];

   private void fill(int position) {
      for (int value = 0; value < HammingCodeTable.BYTE_VALUES; value++) {
         final int doubleWord = Conversions.toUnsignedInt(value) << (position * HammingCodeTable.BYTE_BITS);
         _checkBitsFlipped[position * HammingCodeTable.BYTE_VALUES + value] = Word16
               .fromInt(HammingCode.checkBits(doubleWord) & 0xFFFF ^ _checkBitsOfZero & 0xFFFF);
      }
   }

   private int checkBitsFlippedBy(int doubleWord, int position) {
      final int value = Conversions.toInt(doubleWord >>> (position * HammingCodeTable.BYTE_BITS) & HammingCodeTable.BYTE_MASK);
      return _checkBitsFlipped[position * HammingCodeTable.BYTE_VALUES + value] & 0xFFFF;
   }

   public HammingCodeTable() {
      _checkBitsOfZero = HammingCode.checkBits(0);
      for (int position = 0; position < HammingCodeTable.BYTES; position++) {
         fill(position);
      }
   }

   public final short checkBits(int doubleWord) {
      int bits = _checkBitsOfZero & 0xFFFF;
      for (int position = 0; position < HammingCodeTable.BYTES; position++) {
         bits ^= checkBitsFlippedBy(doubleWord, position);
      }
      return Word16.fromInt(bits);
   }

   public final int syndrome(int doubleWord, short storedCheckBits) {
      return (checkBits(doubleWord) & 0xFFFF ^ storedCheckBits & 0xFFFF) >> HammingCodeTable.PARITY_BIT_SIZE;
   }

   public final boolean parityError(int doubleWord, short storedCheckBits) {
      return (checkBits(doubleWord) & 0xFFFF) != (storedCheckBits & 0xFFFF) && HammingCode.parityError(doubleWord, storedCheckBits);
   }

   public final int corrected(int doubleWord, short storedCheckBits) {
      return (checkBits(doubleWord) & 0xFFFF) == (storedCheckBits & 0xFFFF) ? doubleWord : HammingCode.corrected(doubleWord, storedCheckBits);
   }

   public void dispose() {
   }

}
