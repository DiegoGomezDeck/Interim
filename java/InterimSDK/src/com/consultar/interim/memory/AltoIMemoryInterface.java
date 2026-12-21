package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class AltoIMemoryInterface implements MemoryInterface {

   private static final short ODD_WORD           = (short) 1;
   private static final short UNSTROBED          = (short) 0;
   private static final short UNSTROBED_ODD_WORD = (short) 0177777;
   private static final int   FIRST_IO_ADDRESS   = 0177000;
   private static final int   MAR_CYCLE          = 1;
   private static final int   FIRST_WORD_FETCHED = 4;
   private static final int   ODD_WORD_FETCHED   = 5;
   private static final int   FIRST_WORD_MD      = 5;
   private static final int   ODD_WORD_MD        = 6;
   private static final int   NEXT_REFERENCE     = 6;
   private static final int   REFERENCE_ENDED    = 7;

   private final MainMemory _mainMemory;
   private short            _mar;
   private Task             _task;
   private boolean          _extended;
   private boolean          _referencing;
   private int              _cycle;
   private short            _firstWord;
   private short            _oddWord;

   private short oddAddress() {
      return Word16.fromInt(_mar & 0xFFFF | AltoIMemoryInterface.ODD_WORD & 0xFFFF);
   }

   private boolean isIOReference() {
      return (_mar & 0xFFFF) >= AltoIMemoryInterface.FIRST_IO_ADDRESS;
   }

   private boolean isOddMAR() {
      return (_mar & 0xFFFF & (AltoIMemoryInterface.ODD_WORD & 0xFFFF)) != 0;
   }

   private short unstrobedMD() {
      if (isIOReference()) {
         return _mainMemory.read(_mar & 0xFFFF, _task, _extended);
      }
      return isOddMAR() ? AltoIMemoryInterface.UNSTROBED_ODD_WORD : AltoIMemoryInterface.UNSTROBED;
   }

   private boolean isReadyForMD() {
      return !_referencing || _cycle >= AltoIMemoryInterface.FIRST_WORD_MD;
   }

   public AltoIMemoryInterface(MainMemory mainMemory) {
      _mainMemory  = mainMemory;
      _mar         = (short) 0;
      _task        = Task.EMULATOR;
      _extended    = false;
      _referencing = false;
      _cycle       = 0;
      _firstWord   = (short) 0;
      _oddWord     = (short) 0;
   }

   @Override
   public short mar() {
      return _mar;
   }

   @Override
   public boolean isReadyForMAR() {
      return !_referencing || _cycle >= AltoIMemoryInterface.NEXT_REFERENCE;
   }

   @Override
   public boolean isReadyForReadMD() {
      return isReadyForMD();
   }

   @Override
   public boolean isReadyForLoadMD() {
      return isReadyForMD();
   }

   @Override
   public void loadMAR(short address, Task task, boolean extended, boolean refresh) {
      _mar         = address;
      _task        = task;
      _extended    = extended;
      _referencing = true;
      _cycle       = AltoIMemoryInterface.MAR_CYCLE;
   }

   @Override
   public void cycle() {
      if (!_referencing) {
         return;
      }
      _cycle++;
      if (_cycle == AltoIMemoryInterface.FIRST_WORD_FETCHED) {
         _firstWord = _mainMemory.read(_mar & 0xFFFF, _task, _extended);
      }
      else if (_cycle == AltoIMemoryInterface.ODD_WORD_FETCHED) {
         _oddWord = _mainMemory.read(oddAddress() & 0xFFFF, _task, _extended);
      }
      else if (_cycle == AltoIMemoryInterface.REFERENCE_ENDED) {
         _referencing = false;
      }
   }

   @Override
   public short readMD() {
      if (!_referencing) {
         return unstrobedMD();
      }
      final boolean odd = _cycle == AltoIMemoryInterface.ODD_WORD_MD;
      if (isIOReference()) {
         return _mainMemory.read((odd ? oddAddress() : _mar) & 0xFFFF, _task, _extended);
      }
      return odd ? _oddWord : _firstWord;
   }

   @Override
   public void loadMD(short word) {
      if (!_referencing || _cycle < AltoIMemoryInterface.FIRST_WORD_MD) {
         return;
      }
      _mainMemory.write((_cycle == AltoIMemoryInterface.ODD_WORD_MD ? oddAddress() : _mar) & 0xFFFF, word, _task, _extended);
   }

   @Override
   public void saveTo(SnapshotWriter writer) {
      writer.writeWord(_mar);
      writer.writeInt(_task.getValue());
      writer.writeBool(_extended);
      writer.writeBool(_referencing);
      writer.writeInt(_cycle);
      writer.writeWord(_firstWord);
      writer.writeWord(_oddWord);
   }

   @Override
   public void restoreFrom(SnapshotReader reader) {
      _mar         = reader.readWord();
      _task        = Task.forValue(reader.readInt());
      _extended    = reader.readBool();
      _referencing = reader.readBool();
      _cycle       = reader.readInt();
      _firstWord   = reader.readWord();
      _oddWord     = reader.readWord();
   }

   public void dispose() {
   }

}
