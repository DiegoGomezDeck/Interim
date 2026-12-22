package com.consultar.interim.orbit;

import com.consultar.interim.words.Word16;

public class JumperedROSCable extends ROSStatusWords {

   private static final int COMMAND_WORD    = 0;
   private static final int COMPLEMENT_WORD = 1;

   private short _command;

   public JumperedROSCable() {
      super();
      _command = (short) 0;
   }

   @Override
   public void command(short word) {
      _command = word;
   }

   @Override
   public short statusWord(int word) {
      if (word == JumperedROSCable.COMMAND_WORD) {
         return _command;
      }
      if (word == JumperedROSCable.COMPLEMENT_WORD) {
         return Word16.fromInt(~(_command & 0xFFFF));
      }
      return (short) 0;
   }

}
