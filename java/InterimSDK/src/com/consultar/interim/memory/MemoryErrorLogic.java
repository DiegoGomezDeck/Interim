package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class MemoryErrorLogic {

   private static final int   MEAR               = 0177024;
   private static final int   MESR               = 0177025;
   private static final int   MECR               = 0177026;
   private static final short WRITE_ONLY         = (short) 0;
   private static final short NO_ERROR           = (short) 0;
   private static final int   PARITY_BIT_SIZE    = 1;
   private static final int   PARITY_BIT         = 1;
   private static final int   HAMMING_CODE_SHIFT = 10;
   private static final int   PARITY_ERROR_SHIFT = 9;
   private static final int   PARITY_BIT_SHIFT   = 8;
   private static final int   SYNDROME_SHIFT     = 2;
   private static final short ERROR_CORRECTION   = (short) 0000002;
   private static final short SINGLE_BIT_WAKEUP  = (short) 0000010;
   private static final short DOUBLE_BIT_WAKEUP  = (short) 0000004;
   private static final short ERROR_BITS         = (short) 0001374;
   private static final short PARITY_ERROR       = (short) 0001000;
   private static final short TEST_MODE          = (short) 0000020;
   private static final int   TEST_BITS_SHIFT    = 5;
   private static final int   CHECK_BITS         = 0177;

   private NoPARTWakeup     _noPARTWakeup;
   private HammingCodeTable _hammingCode;
   private PARTWakeup       _partWakeup;
   private short            _mear;
   private short            _mesr;
   private short            _mecr;
   private boolean          _tfirst;
   private boolean          _testMode;

   private static short errorStatus(short checkBits, boolean parityError, int syndrome, int bank) {
      final int hammingCode = (checkBits & 0xFFFF) >> MemoryErrorLogic.PARITY_BIT_SIZE;
      final int parityBit   = checkBits & 0xFFFF & MemoryErrorLogic.PARITY_BIT;
      return Word16.fromInt(hammingCode << MemoryErrorLogic.HAMMING_CODE_SHIFT | Word16.bitOf(parityError) << MemoryErrorLogic.PARITY_ERROR_SHIFT
            | parityBit << MemoryErrorLogic.PARITY_BIT_SHIFT | syndrome << MemoryErrorLogic.SYNDROME_SHIFT | bank);
   }

   private short testCheckBits() {
      return Word16.fromInt(Word16.shiftRight(Word16.complement(_mecr), MemoryErrorLogic.TEST_BITS_SHIFT) & 0xFFFF & MemoryErrorLogic.CHECK_BITS);
   }

   private boolean clocksHLATCH() {
      return (_mecr & 0xFFFF & (MemoryErrorLogic.ERROR_CORRECTION & 0xFFFF)) != 0;
   }

   private boolean holdsError() {
      return (_mesr & 0xFFFF & (MemoryErrorLogic.ERROR_BITS & 0xFFFF)) != (MemoryErrorLogic.NO_ERROR & 0xFFFF);
   }

   private boolean enablesWAKEPART() {
      final boolean pok = (_mesr & 0xFFFF & (MemoryErrorLogic.PARITY_ERROR & 0xFFFF)) == (MemoryErrorLogic.NO_ERROR & 0xFFFF);
      return (_mecr & 0xFFFF & (MemoryErrorLogic.SINGLE_BIT_WAKEUP & 0xFFFF)) == 0
            || (pok && (_mecr & 0xFFFF & (MemoryErrorLogic.DOUBLE_BIT_WAKEUP & 0xFFFF)) == 0);
   }

   public MemoryErrorLogic() {
      _noPARTWakeup = new NoPARTWakeup();
      _hammingCode  = new HammingCodeTable();
      _partWakeup   = _noPARTWakeup;
      _mear         = (short) 0;
      _mesr         = MemoryErrorLogic.NO_ERROR;
      _mecr         = Word16.ALL_ONES;
      _tfirst       = false;
      _testMode     = false;
   }

   public final void connectPARTWakeup(PARTWakeup wakeup) {
      _partWakeup = wakeup;
   }

   public final void clockTESTMODE(Task task) {
      _testMode = _tfirst && (_mecr & 0xFFFF & (MemoryErrorLogic.TEST_MODE & 0xFFFF)) == 0 && task == Task.EMULATOR;
      if (_testMode) {
         _tfirst = false;
      }
   }

   public final void reference(int address, int bank, int doubleWord, short checkBits) {
      if (!clocksHLATCH() || holdsError()) {
         return;
      }
      _mear = Word16.fromInt(address);
      _mesr = MemoryErrorLogic.errorStatus(checkBits, _hammingCode.parityError(doubleWord, checkBits), _hammingCode.syndrome(doubleWord, checkBits),
                                           bank);
   }

   public final short storedCheckBits(int doubleWord) {
      return _testMode ? testCheckBits() : _hammingCode.checkBits(doubleWord);
   }

   public final void clockWAKEPART() {
      if (holdsError() && enablesWAKEPART()) {
         _partWakeup.wakePART();
      }
   }

   public static boolean decodes(int address) {
      return address >= MemoryErrorLogic.MEAR && address <= MemoryErrorLogic.MECR;
   }

   public final short read(int address) {
      if (address == MemoryErrorLogic.MEAR) {
         return _mear;
      }
      return address == MemoryErrorLogic.MESR ? Word16.complement(_mesr) : MemoryErrorLogic.WRITE_ONLY;
   }

   public final void write(int address, short word) {
      if (address == MemoryErrorLogic.MESR) {
         _mesr = MemoryErrorLogic.NO_ERROR;
      }
      else if (address == MemoryErrorLogic.MECR) {
         _mecr   = word;
         _tfirst = true;
      }
   }

   public final void bootstrap() {
      _mecr = Word16.ALL_ONES;
   }

   public final int corrected(int doubleWord, short checkBits) {
      return clocksHLATCH() ? _hammingCode.corrected(doubleWord, checkBits) : doubleWord;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeWord("MEAR", _mear);
      writer.writeWord("MESR", _mesr);
      writer.writeWord("MECR", _mecr);
      writer.writeBool("TFIRST", _tfirst);
      writer.writeBool("TESTMODE", _testMode);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _mear     = reader.readWord("MEAR", _mear);
      _mesr     = reader.readWord("MESR", _mesr);
      _mecr     = reader.readWord("MECR", _mecr);
      _tfirst   = reader.readBool("TFIRST", _tfirst);
      _testMode = reader.readBool("TESTMODE", _testMode);
   }

   public void dispose() {
   }

}
