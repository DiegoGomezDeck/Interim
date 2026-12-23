package com.consultar.interim.cpu;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class ControlRAM implements MicroInstructionMemory {

   private static final int         BANK_WORDS    = 1024;
   private static final int         BANKS         = 3;
   private static final int         WORDS         = ControlRAM.BANKS * ControlRAM.BANK_WORDS;
   private static final int         HALFWORDS     = 2;
   private static final int         HALFWORD_BITS = 16;
   private static final int         BANKSEL_3     = 3;
   private static final int         RAM2          = 2;
   private static final Word16Field BANKSEL       = new Word16Field(12, 2);
   private static final Word16Field RAM_OR_ROM    = new Word16Field(11, 1);
   private static final Word16Field HALFSEL       = new Word16Field(10, 1);
   private static final Word16Field WORD_ADDRESS  = new Word16Field(0, 10);

   private final ControlMemoryConfiguration _configuration;
   private int[]                            _words        = new int[3072];
   private MicroInstruction[]               _instructions = new MicroInstruction[3072];
   private short                            _addressRegister;

   private boolean selectsROM() {
      return ControlRAM.RAM_OR_ROM.isSetIn(_addressRegister);
   }

   private boolean readsHighHalf() {
      return ControlRAM.HALFSEL.isSetIn(_addressRegister);
   }

   private int bank() {
      final int banksel = _configuration.banksel(_addressRegister);
      return banksel == ControlRAM.BANKSEL_3 ? ControlRAM.RAM2 : banksel;
   }

   private int selectedAddress() {
      return bank() * ControlRAM.BANK_WORDS + ControlRAM.WORD_ADDRESS.extractFrom(_addressRegister);
   }

   private void store(int address, int word) {
      if (_instructions[address] != null) {
         _instructions[address].dispose();
      }
      _words[address]        = word;
      _instructions[address] = new MicroInstruction(word);
   }

   public ControlRAM(ControlMemoryConfiguration configuration) {
      _configuration   = configuration;
      _addressRegister = (short) 0;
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
      _addressRegister = aluOutput;
   }

   public final short readHalfword(MicroInstructionMemory rom0, int mpc) {
      final int word      = selectsROM() ? rom0.read(mpc).word() : _words[selectedAddress()];
      final int halfwords = word ^ MicroInstruction.INVERTED_BITS;
      return Word16.fromUnsignedInt(readsHighHalf() ? halfwords >>> ControlRAM.HALFWORD_BITS : halfwords);
   }

   public final void write(short high, short low) {
      if (selectsROM()) {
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
      writer.openBlock("words");
      for (int address = 0; address < ControlRAM.WORDS; address++) {
         writer.appendWord(Word16.fromUnsignedInt(_words[address] >>> ControlRAM.HALFWORD_BITS));
         writer.appendWord(Word16.fromUnsignedInt(_words[address]));
      }
      writer.closeBlock();
      writer.writeBool("selectsROM", selectsROM());
      writer.writeInt("bank", bank());
      writer.writeInt("address", ControlRAM.WORD_ADDRESS.extractFrom(_addressRegister));
      writer.writeBool("readsHighHalf", readsHighHalf());
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("words", ControlRAM.HALFWORDS * ControlRAM.WORDS);
      for (int address = 0; address < ControlRAM.WORDS; address++) {
         final int high = reader.nextWord(Word16.fromUnsignedInt(_words[address] >>> ControlRAM.HALFWORD_BITS)) & 0xFFFF;
         final int low  = reader.nextWord(Word16.fromUnsignedInt(_words[address])) & 0xFFFF;
         store(address, (high << ControlRAM.HALFWORD_BITS) | low);
      }
      reader.closeBlock();
      final boolean rom       = reader.readBool("selectsROM", selectsROM());
      final int     savedBank = reader.readInt("bank", bank());
      final int     word      = reader.readInt("address", ControlRAM.WORD_ADDRESS.extractFrom(_addressRegister));
      final boolean highHalf  = reader.readBool("readsHighHalf", readsHighHalf());
      _addressRegister = Word16.fromInt(ControlRAM.BANKSEL.wordOf(savedBank) & 0xFFFF | ControlRAM.RAM_OR_ROM.wordOf(Word16.bitOf(rom)) & 0xFFFF
            | ControlRAM.HALFSEL.wordOf(Word16.bitOf(highHalf)) & 0xFFFF | ControlRAM.WORD_ADDRESS.wordOf(word) & 0xFFFF);
   }

}
