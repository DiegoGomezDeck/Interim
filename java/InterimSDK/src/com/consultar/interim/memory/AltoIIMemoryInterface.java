package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class AltoIIMemoryInterface implements MemoryInterface {

   private static final short OTHER_WORD         = (short) 1;
   private static final int   FIRST_IO_ADDRESS   = 0177000;
   private static final int   MAR_CYCLE          = 1;
   private static final int   FIRST_LOAD_MD      = 3;
   private static final int   FIRST_WORD_FETCHED = 3;
   private static final int   LAST_LOAD_MD       = 4;
   private static final int   OTHER_WORD_FETCHED = 4;
   private static final int   FIRST_READ_MD      = 5;
   private static final int   REFERENCE_ENDED    = 6;

   private final MainMemory _mainMemory;
   private short            _mar;
   private Task             _task;
   private boolean          _extended;
   private boolean          _refresh;
   private boolean          _referencing;
   private int              _cycle;
   private short            _firstWord;
   private short            _otherWord;
   private boolean          _nextIsOtherWord;
   private boolean          _readsMD;

   private short otherAddress() {
      return Word16.fromInt(_mar & 0xFFFF ^ AltoIIMemoryInterface.OTHER_WORD & 0xFFFF);
   }

   private boolean isIOReference() {
      return (_mar & 0xFFFF) >= AltoIIMemoryInterface.FIRST_IO_ADDRESS;
   }

   private boolean takeOtherWord() {
      final boolean other = _nextIsOtherWord;
      _nextIsOtherWord = !_nextIsOtherWord;
      return other;
   }

   public AltoIIMemoryInterface(MainMemory mainMemory) {
      _mainMemory      = mainMemory;
      _mar             = (short) 0;
      _task            = Task.EMULATOR;
      _extended        = false;
      _refresh         = false;
      _referencing     = false;
      _cycle           = 0;
      _firstWord       = (short) 0;
      _otherWord       = (short) 0;
      _nextIsOtherWord = false;
      _readsMD         = false;
   }

   @Override
   public short mar() {
      return _mar;
   }

   @Override
   public boolean isReadyForMAR() {
      return !_referencing;
   }

   @Override
   public boolean isReadyForReadMD() {
      return !_referencing || _cycle >= AltoIIMemoryInterface.FIRST_READ_MD;
   }

   @Override
   public boolean isReadyForLoadMD() {
      return !_referencing || _cycle >= AltoIIMemoryInterface.FIRST_LOAD_MD;
   }

   @Override
   public void loadMAR(short address, Task task, boolean extended, boolean refresh) {
      _mar             = address;
      _task            = task;
      _extended        = extended;
      _refresh         = refresh;
      _referencing     = true;
      _cycle           = AltoIIMemoryInterface.MAR_CYCLE;
      _nextIsOtherWord = false;
   }

   @Override
   public void cycle() {
      _readsMD = false;
      if (!_referencing) {
         return;
      }
      _cycle++;
      if (_cycle == AltoIIMemoryInterface.FIRST_WORD_FETCHED) {
         _mainMemory.reference(_mar & 0xFFFF, _task, _extended, _refresh);
         _firstWord = _mainMemory.read(_mar & 0xFFFF, _task, _extended);
      }
      else if (_cycle == AltoIIMemoryInterface.OTHER_WORD_FETCHED) {
         _otherWord = _mainMemory.read(otherAddress() & 0xFFFF, _task, _extended);
         _mainMemory.clockWAKEPART();
      }
      else if (_cycle == AltoIIMemoryInterface.REFERENCE_ENDED) {
         _referencing = false;
      }
   }

   @Override
   public short readMD() {
      final boolean other = takeOtherWord();
      _readsMD = true;
      if (isIOReference()) {
         return _mainMemory.read((other ? otherAddress() : _mar) & 0xFFFF, _task, _extended);
      }
      return other ? _otherWord : _firstWord;
   }

   @Override
   public void loadMD(short word) {
      if (_readsMD) {
         takeOtherWord();
      }
      if (!_referencing || _cycle > AltoIIMemoryInterface.LAST_LOAD_MD) {
         return;
      }
      _mainMemory.write((takeOtherWord() ? otherAddress() : _mar) & 0xFFFF, word, _task, _extended);
   }

   @Override
   public void saveTo(SnapshotWriter writer) {
      writer.writeWord(_mar);
      writer.writeInt(_task.getValue());
      writer.writeBool(_extended);
      writer.writeBool(_refresh);
      writer.writeBool(_referencing);
      writer.writeInt(_cycle);
      writer.writeWord(_firstWord);
      writer.writeWord(_otherWord);
      writer.writeBool(_nextIsOtherWord);
   }

   @Override
   public void restoreFrom(SnapshotReader reader) {
      _mar             = reader.readWord();
      _task            = Task.forValue(reader.readInt());
      _extended        = reader.readBool();
      _refresh         = reader.readBool();
      _referencing     = reader.readBool();
      _cycle           = reader.readInt();
      _firstWord       = reader.readWord();
      _otherWord       = reader.readWord();
      _nextIsOtherWord = reader.readBool();
   }

   public void dispose() {
   }

}
