package com.consultar.interim.cpu;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class ControlRAM implements MicroInstructionMemory {

   private static final int         BANK_WORDS    = 1024;
   private static final int         BANKS         = 3;
   private static final int         WORDS         = ControlRAM.BANKS * ControlRAM.BANK_WORDS;
   private static final int         HALFWORD_BITS = 16;
   private static final Word16Field RAM_OR_ROM    = new Word16Field(11, 1);
   private static final Word16Field HALFSEL       = new Word16Field(10, 1);
   private static final Word16Field WORD_ADDRESS  = new Word16Field(0, 10);

   private final ControlMemoryConfiguration _configuration;
   private int[]                            _words        = new int[3072];
   private MicroInstruction[]               _instructions = new MicroInstruction[3072];
   private boolean                          _selectsROM;
   private int                              _bank;
   private int                              _address;
   private boolean                          _readsHighHalf;

   private int selectedAddress() {
      if (_bank >= ControlRAM.BANKS) {
         throw new RuntimeException("BANKSEL 3 is undefined");
      }
      return _bank * ControlRAM.BANK_WORDS + _address;
   }

   private void store(int address, int word) {
      if (_instructions[address] != null) {
         _instructions[address].dispose();
      }
      _words[address]        = word;
      _instructions[address] = new MicroInstruction(word);
   }

   public ControlRAM(ControlMemoryConfiguration configuration) {
      _configuration = configuration;
      _selectsROM    = false;
      _bank          = 0;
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
      _bank          = _configuration.banksel(aluOutput);
      _address       = ControlRAM.WORD_ADDRESS.extractFrom(aluOutput);
      _readsHighHalf = ControlRAM.HALFSEL.isSetIn(aluOutput);
   }

   public final boolean selectsUndefinedBank() {
      return !_selectsROM && _bank >= ControlRAM.BANKS;
   }

   public final short readHalfword(MicroInstructionMemory rom0, int mpc) {
      final int word      = _selectsROM ? rom0.read(mpc).word() : _words[selectedAddress()];
      final int halfwords = word ^ MicroInstruction.INVERTED_BITS;
      return Word16.fromUnsignedInt(_readsHighHalf ? halfwords >>> ControlRAM.HALFWORD_BITS : halfwords);
   }

   public final void write(short high, short low) {
      if (_selectsROM) {
         return;
      }
      final int highHalf = high & 0xFFFF;
      store(selectedAddress(), ((highHalf << ControlRAM.HALFWORD_BITS) | low & 0xFFFF) ^ MicroInstruction.INVERTED_BITS);
   }

   @Override
   public MicroInstruction read(int address) {
      return _instructions[address];
   }

   public final MicroInstruction read(MicroInstructionBank bank, int address) {
      return read((bank.getValue() - MicroInstructionBank.RAM0.getValue()) * ControlRAM.BANK_WORDS + address);
   }

   public final void saveTo(SnapshotWriter writer) {
      for (int address = 0; address < ControlRAM.WORDS; address++) {
         writer.writeInt(Conversions.toInt(_words[address]));
      }
      writer.writeBool(_selectsROM);
      writer.writeInt(_bank);
      writer.writeInt(_address);
      writer.writeBool(_readsHighHalf);
   }

   public final void restoreFrom(SnapshotReader reader) {
      for (int address = 0; address < ControlRAM.WORDS; address++) {
         store(address, Conversions.toUnsignedInt(reader.readInt()));
      }
      _selectsROM    = reader.readBool();
      _bank          = reader.readInt();
      _address       = reader.readInt();
      _readsHighHalf = reader.readBool();
   }

}
