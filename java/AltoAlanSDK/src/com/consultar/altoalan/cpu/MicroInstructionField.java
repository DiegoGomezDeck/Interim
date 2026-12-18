package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Conversions;
import com.consultar.altoalan.words.Word16;

public class MicroInstructionField {

   private final int _offset;
   private final int _mask;

   public MicroInstructionField(int offset, int width) {
      _offset = offset;
      _mask   = (1 << width) - 1;
   }

   public final int extractFrom(int microInstructionWord) {
      return Word16.fromUnsignedInt(microInstructionWord >>> _offset) & 0xFFFF & _mask;
   }

   public final boolean isSetIn(int microInstructionWord) {
      return extractFrom(microInstructionWord) != 0;
   }

   public final int wordOf(int value) {
      return Conversions.toUnsignedInt(value) << _offset;
   }

   public void dispose() {
   }

}
