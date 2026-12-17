package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Word16;
import com.consultar.altoalan.words.Word16Field;

public class ControlRAM implements MicroInstructionMemory {

   private static final int         WORDS             = 1024;
   private static final int         HALFWORD_BITS     = 16;
   private static final int         F1_HIGH_ORDER_BIT = 0x00080000;
   private static final int         F2_HIGH_ORDER_BIT = 0x00008000;
   private static final int         LOAD_L_BIT        = 0x00000400;
   private static final int         INVERTED_BITS     = ControlRAM.F1_HIGH_ORDER_BIT | ControlRAM.F2_HIGH_ORDER_BIT | ControlRAM.LOAD_L_BIT;
   private static final Word16Field RAM_OR_ROM        = new Word16Field(11, 1);
   private static final Word16Field HALFSEL           = new Word16Field(10, 1);
   private static final Word16Field WORD_ADDRESS      = new Word16Field(0, 10);

   private int[]              _words        = new int[1024];
   private MicroInstruction[] _instructions = new MicroInstruction[1024];
   private boolean            _selectsROM;
   private int                _address;
   private boolean            _readsHighHalf;

   public ControlRAM() {
      _selectsROM    = false;
      _address       = 0;
      _readsHighHalf = false;
      for (int address = 0; address < ControlRAM.WORDS; address++) {
         _words[address]        = 0;
         _instructions[address] = new MicroInstruction(_words[address]);
      }
   }

   public void dispose() {
      for (int address = 0; address < ControlRAM.WORDS; address++) {
         if (_instructions[address] != null) {
            _instructions[address].dispose();
         }
      }
   }

   public final void loadAddress(short aluOutput) {
      _selectsROM    = ControlRAM.RAM_OR_ROM.isSetIn(aluOutput);
      _address       = ControlRAM.WORD_ADDRESS.extractFrom(aluOutput);
      _readsHighHalf = ControlRAM.HALFSEL.isSetIn(aluOutput);
   }

   public final short readHalfword() {
      if (_selectsROM) {
         throw new RuntimeException("reading the control ROM not emulated yet");
      }
      final int halfwords = _words[_address] ^ ControlRAM.INVERTED_BITS;
      return Word16.fromUnsignedInt(_readsHighHalf ? halfwords >>> ControlRAM.HALFWORD_BITS : halfwords);
   }

   public final void write(short high, short low) {
      if (_selectsROM) {
         return;
      }
      final int highHalf = high & 0xFFFF;
      if (_instructions[_address] != null) {
         _instructions[_address].dispose();
      }
      _words[_address]        = ((highHalf << ControlRAM.HALFWORD_BITS) | low & 0xFFFF) ^ ControlRAM.INVERTED_BITS;
      _instructions[_address] = new MicroInstruction(_words[_address]);
   }

   @Override
   public MicroInstruction read(int address) {
      return _instructions[address];
   }

}
