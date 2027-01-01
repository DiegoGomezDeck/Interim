package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class AltoIIMemoryInterface implements MemoryInterface {

   private static final short OTHER_WORD         = (short) 1;
   private static final int   MAR_CYCLE          = 1;
   private static final int   FIRST_LOAD_MD      = 3;
   private static final int   FIRST_WORD_FETCHED = 3;
   private static final int   LAST_LOAD_MD       = 4;
   private static final int   OTHER_WORD_FETCHED = 4;
   private static final int   FIRST_READ_MD      = 5;
   private static final int   REFERENCE_ENDED    = 6;
   private static final short NOT_FETCHED        = (short) 0;

   private final MainMemory  _mainMemory;
   private short             _mar;
   private Task              _task;
   private boolean           _extended;
   private boolean           _refresh;
   private int               _cycle;
   private short             _firstWord;
   private short             _otherWord;
   private boolean           _nextIsOtherWord;
   private boolean           _readMDThisMicroinstruction;
   private MemoryOperation[] _ready = new MemoryOperation[7];

   private short otherAddress() {
      return Word16.fromInt(_mar & 0xFFFF ^ AltoIIMemoryInterface.OTHER_WORD & 0xFFFF);
   }

   private short selectedAddress() {
      return _nextIsOtherWord ? otherAddress() : _mar;
   }

   private short selectedWord() {
      if (isIOReference()) {
         return _mainMemory.read(selectedAddress() & 0xFFFF, _task, _extended);
      }
      return _nextIsOtherWord ? _otherWord : _firstWord;
   }

   private void toggleWordSelect() {
      _nextIsOtherWord = !_nextIsOtherWord;
   }

   private boolean isIOReference() {
      return MemoryMap.isIOAddress(_mar & 0xFFFF);
   }

   private short fetchedWord(int address) {
      return isIOReference() ? AltoIIMemoryInterface.NOT_FETCHED : _mainMemory.read(address, _task, _extended);
   }

   private boolean isReferencing() {
      return _cycle < AltoIIMemoryInterface.REFERENCE_ENDED;
   }

   private static MemoryOperation readyIn(int cycle) {
      if (cycle >= AltoIIMemoryInterface.REFERENCE_ENDED) {
         return MemoryOperation.LOAD_MAR;
      }
      if (cycle >= AltoIIMemoryInterface.FIRST_READ_MD) {
         return MemoryOperation.READ_MD;
      }
      return cycle >= AltoIIMemoryInterface.FIRST_LOAD_MD ? MemoryOperation.LOAD_MD : MemoryOperation.NONE;
   }

   private static int restoredCycle(int cycle) {
      return cycle >= AltoIIMemoryInterface.MAR_CYCLE && cycle < AltoIIMemoryInterface.REFERENCE_ENDED ? cycle
            : AltoIIMemoryInterface.REFERENCE_ENDED;
   }

   public AltoIIMemoryInterface(MainMemory mainMemory) {
      _mainMemory                 = mainMemory;
      _mar                        = (short) 0;
      _task                       = Task.EMULATOR;
      _extended                   = false;
      _refresh                    = false;
      _cycle                      = AltoIIMemoryInterface.REFERENCE_ENDED;
      _firstWord                  = (short) 0;
      _otherWord                  = (short) 0;
      _nextIsOtherWord            = false;
      _readMDThisMicroinstruction = false;
      for (int cycle = 0; cycle <= AltoIIMemoryInterface.REFERENCE_ENDED; cycle++) {
         _ready[cycle] = AltoIIMemoryInterface.readyIn(cycle);
      }
   }

   @Override
   public short mar() {
      return _mar;
   }

   @Override
   public void loadMAR(short address, Task task, boolean extended, boolean refresh) {
      _mar             = address;
      _task            = task;
      _extended        = extended;
      _refresh         = refresh;
      _cycle           = AltoIIMemoryInterface.MAR_CYCLE;
      _nextIsOtherWord = false;
   }

   @Override
   public MemoryOperation cycle() {
      _readMDThisMicroinstruction  = false;
      _cycle                      += Word16.bitOf(isReferencing());
      if (_cycle == AltoIIMemoryInterface.FIRST_WORD_FETCHED) {
         _mainMemory.reference(_mar & 0xFFFF, _task, _extended, _refresh);
         _firstWord = fetchedWord(_mar & 0xFFFF);
      }
      else if (_cycle == AltoIIMemoryInterface.OTHER_WORD_FETCHED) {
         _otherWord = fetchedWord(otherAddress() & 0xFFFF);
         _mainMemory.clockWAKEPART();
      }
      return _ready[_cycle];
   }

   @Override
   public short readMD() {
      final short word = selectedWord();
      _readMDThisMicroinstruction = true;
      toggleWordSelect();
      return word;
   }

   @Override
   public void loadMD(short word) {
      if (_readMDThisMicroinstruction) {
         toggleWordSelect();
      }
      if (_cycle > AltoIIMemoryInterface.LAST_LOAD_MD) {
         return;
      }
      _mainMemory.write(selectedAddress() & 0xFFFF, word, _task, _extended);
      toggleWordSelect();
   }

   @Override
   public void saveTo(SnapshotWriter writer) {
      writer.writeWord("MAR", _mar);
      writer.writeInt("task", _task.getValue());
      writer.writeBool("extended", _extended);
      writer.writeBool("refresh", _refresh);
      writer.writeBool("referencing", isReferencing());
      writer.writeInt("cycle", _cycle);
      writer.writeWord("firstWord", _firstWord);
      writer.writeWord("otherWord", _otherWord);
      writer.writeBool("nextIsOtherWord", _nextIsOtherWord);
   }

   @Override
   public void restoreFrom(SnapshotReader reader) {
      _mar             = reader.readWord("MAR", _mar);
      _task            = Task.forValue(reader.readInt("task", _task.getValue()));
      _extended        = reader.readBool("extended", _extended);
      _refresh         = reader.readBool("refresh", _refresh);
      _cycle           = AltoIIMemoryInterface.restoredCycle(reader.readInt("cycle", _cycle));
      _firstWord       = reader.readWord("firstWord", _firstWord);
      _otherWord       = reader.readWord("otherWord", _otherWord);
      _nextIsOtherWord = reader.readBool("nextIsOtherWord", _nextIsOtherWord);
   }

   public void dispose() {
   }

}
