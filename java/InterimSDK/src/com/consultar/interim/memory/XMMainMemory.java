package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.microcode.Tasks;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class XMMainMemory implements MainMemory {

   private static final int   BANK_WORDS         = 0200000;
   private static final int   FIRST_BANK_ADDRESS = 0177740;
   private static final short BANK_FILL          = (short) 0177760;
   private static final int   NORMAL_BANK_SHIFT  = 2;
   private static final int   BANK_MASK          = 3;
   private static final int   ODD_WORD           = 1;
   private static final int   EVEN_WORD_BITS     = 0xFFFF0000;
   private static final int   ODD_WORD_BITS      = 0x0000FFFF;

   private final IOArea     _ioArea;
   private MemoryBoards     _boards;
   private MemoryErrorLogic _errorLogic;
   private short[]          _bankRegisters = new short[16];

   private static boolean isBankRegister(int address) {
      return address >= XMMainMemory.FIRST_BANK_ADDRESS && address < XMMainMemory.FIRST_BANK_ADDRESS + Tasks.COUNT;
   }

   private short readIOPage(int address) {
      if (MemoryErrorLogic.decodes(address)) {
         return _errorLogic.read(address);
      }
      if (XMMainMemory.isBankRegister(address)) {
         return Word16.fromInt(XMMainMemory.BANK_FILL & 0xFFFF | _bankRegisters[address - XMMainMemory.FIRST_BANK_ADDRESS] & 0xFFFF);
      }
      return _ioArea.read(address);
   }

   private void writeIOPage(int address, short word) {
      if (MemoryErrorLogic.decodes(address)) {
         _errorLogic.write(address, word);
      }
      else if (XMMainMemory.isBankRegister(address)) {
         _bankRegisters[address - XMMainMemory.FIRST_BANK_ADDRESS] = word;
      }
      else {
         _ioArea.write(address, word);
      }
   }

   private int bank(Task task, boolean extended) {
      final int bankRegister = _bankRegisters[task.getValue()] & 0xFFFF;
      return extended ? bankRegister & XMMainMemory.BANK_MASK : (bankRegister >> XMMainMemory.NORMAL_BANK_SHIFT) & XMMainMemory.BANK_MASK;
   }

   private int boardAddress(int address, Task task, boolean extended) {
      return bank(task, extended) * XMMainMemory.BANK_WORDS + address;
   }

   private int fetchedDoubleWord(int location) {
      return _errorLogic.corrected(_boards.readDoubleWord(location), _boards.readCheckBits(location));
   }

   private void store(int location, short word) {
      final int doubleWord = XMMainMemory.withWord(fetchedDoubleWord(location), location, word);
      _boards.writeDoubleWord(location, doubleWord, _errorLogic.storedCheckBits(doubleWord));
   }

   private static short wordOf(int doubleWord, int address) {
      return Word16.fromUnsignedInt((address & XMMainMemory.ODD_WORD) != 0 ? doubleWord : doubleWord >>> Word16.BITS);
   }

   private static int withWord(int doubleWord, int address, short word) {
      final int stored = word & 0xFFFF;
      return (address & XMMainMemory.ODD_WORD) != 0 ? (doubleWord & XMMainMemory.EVEN_WORD_BITS) | stored
            : (doubleWord & XMMainMemory.ODD_WORD_BITS) | stored << Word16.BITS;
   }

   private void clearBankRegisters() {
      for (int task = 0; task < Tasks.COUNT; task++) {
         _bankRegisters[task] = (short) 0;
      }
   }

   public XMMainMemory(IOArea ioArea) {
      _ioArea     = ioArea;
      _boards     = new MemoryBoards();
      _errorLogic = new MemoryErrorLogic();
      clearBankRegisters();
   }

   public final short read(int address) {
      return read(address, Task.EMULATOR, false);
   }

   public final void write(int address, short word) {
      write(address, word, Task.EMULATOR, false);
   }

   @Override
   public short read(int address, Task task, boolean extended) {
      if (MemoryMap.isIOAddress(address)) {
         return readIOPage(address);
      }
      final int location = boardAddress(address, task, extended);
      return XMMainMemory.wordOf(fetchedDoubleWord(location), location);
   }

   @Override
   public void write(int address, short word, Task task, boolean extended) {
      if (MemoryMap.isIOAddress(address)) {
         writeIOPage(address, word);
      }
      else {
         store(boardAddress(address, task, extended), word);
      }
   }

   @Override
   public void bootstrap() {
      clearBankRegisters();
      _errorLogic.bootstrap();
   }

   @Override
   public void reference(int address, Task task, boolean extended, boolean refresh) {
      _errorLogic.clockTESTMODE(task);
      if (refresh || MemoryMap.isIOAddress(address)) {
         return;
      }
      final int location = boardAddress(address, task, extended);
      _errorLogic.reference(address, bank(task, extended), _boards.readDoubleWord(location), _boards.readCheckBits(location));
   }

   @Override
   public void clockWAKEPART() {
      _errorLogic.clockWAKEPART();
   }

   @Override
   public void connectPARTWakeup(PARTWakeup wakeup) {
      _errorLogic.connectPARTWakeup(wakeup);
   }

   public final MemoryBoards boards() {
      return _boards;
   }

   @Override
   public void saveTo(SnapshotWriter writer) {
      writer.openSection("boards");
      _boards.saveTo(writer);
      writer.closeSection();
      writer.openBlock("bankRegisters");
      for (int task = 0; task < Tasks.COUNT; task++) {
         writer.appendWord(_bankRegisters[task]);
      }
      writer.closeBlock();
      writer.openSection("error logic");
      _errorLogic.saveTo(writer);
      writer.closeSection();
   }

   @Override
   public void restoreFrom(SnapshotReader reader) {
      reader.openSection("boards");
      _boards.restoreFrom(reader);
      reader.closeSection();
      reader.openBlock("bankRegisters", Tasks.COUNT);
      for (int task = 0; task < Tasks.COUNT; task++) {
         _bankRegisters[task] = reader.nextWord(_bankRegisters[task]);
      }
      reader.closeBlock();
      reader.openSection("error logic");
      _errorLogic.restoreFrom(reader);
      reader.closeSection();
   }

   public void dispose() {
   }

}
