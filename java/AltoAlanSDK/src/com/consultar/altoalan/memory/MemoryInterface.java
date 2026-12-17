package com.consultar.altoalan.memory;

import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.words.Word16;

public class MemoryInterface {

   private static final short OTHER_WORD         = (short) 1;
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
   private boolean          _referencing;
   private int              _cycle;
   private short            _firstWord;
   private short            _otherWord;
   private boolean          _nextIsOtherWord;

   private short otherAddress() {
      return Word16.fromInt(_mar & 0xFFFF ^ MemoryInterface.OTHER_WORD & 0xFFFF);
   }

   private boolean takeOtherWord() {
      final boolean other = _nextIsOtherWord;
      _nextIsOtherWord = !_nextIsOtherWord;
      return other;
   }

   public MemoryInterface(MainMemory mainMemory) {
      _mainMemory      = mainMemory;
      _mar             = (short) 0;
      _task            = Task.EMULATOR;
      _extended        = false;
      _referencing     = false;
      _cycle           = 0;
      _firstWord       = (short) 0;
      _otherWord       = (short) 0;
      _nextIsOtherWord = false;
   }

   public final short mar() {
      return _mar;
   }

   public final boolean isReadyForMAR() {
      return !_referencing;
   }

   public final boolean isReadyForReadMD() {
      return !_referencing || _cycle >= MemoryInterface.FIRST_READ_MD;
   }

   public final boolean isReadyForLoadMD() {
      return !_referencing || _cycle >= MemoryInterface.FIRST_LOAD_MD;
   }

   public final void loadMAR(short address, Task task, boolean extended) {
      _mar             = address;
      _task            = task;
      _extended        = extended;
      _referencing     = true;
      _cycle           = MemoryInterface.MAR_CYCLE;
      _nextIsOtherWord = false;
   }

   public final void cycle() {
      if (!_referencing) {
         return;
      }
      _cycle++;
      if (_cycle == MemoryInterface.FIRST_WORD_FETCHED) {
         _firstWord = _mainMemory.read(_mar & 0xFFFF, _task, _extended);
      }
      else if (_cycle == MemoryInterface.OTHER_WORD_FETCHED) {
         _otherWord = _mainMemory.read(otherAddress() & 0xFFFF, _task, _extended);
      }
      else if (_cycle == MemoryInterface.REFERENCE_ENDED) {
         _referencing = false;
      }
   }

   public final short readMD() {
      return takeOtherWord() ? _otherWord : _firstWord;
   }

   public final void loadMD(short word) {
      if (!_referencing || _cycle > MemoryInterface.LAST_LOAD_MD) {
         return;
      }
      _mainMemory.write((takeOtherWord() ? otherAddress() : _mar) & 0xFFFF, word, _task, _extended);
   }

   public void dispose() {
   }

}
