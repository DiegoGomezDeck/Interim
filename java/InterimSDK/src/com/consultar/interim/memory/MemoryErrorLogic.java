package com.consultar.interim.memory;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class MemoryErrorLogic {

   private static final short NO_ERROR           = (short) 0;
   private static final int   NO_SYNDROME        = 0;
   private static final int   PARITY_BIT_SIZE    = 1;
   private static final int   PARITY_BIT         = 1;
   private static final int   HAMMING_CODE_SHIFT = 10;
   private static final int   PARITY_ERROR_SHIFT = 9;
   private static final int   PARITY_BIT_SHIFT   = 8;
   private static final int   SYNDROME_SHIFT     = 2;
   private static final short ALL_ONES           = (short) 0177777;
   private static final short ERROR_CORRECTION   = (short) 0000002;
   private static final short SINGLE_BIT_WAKEUP  = (short) 0000010;
   private static final short DOUBLE_BIT_WAKEUP  = (short) 0000004;

   private NoPARTWakeup _noPARTWakeup;
   private PARTWakeup   _partWakeup;
   private short        _mear;
   private short        _mesr;
   private short        _mecr;
   private boolean      _error;
   private boolean      _wakesPART;

   private static short errorStatus(short checkBits, boolean parityError, int syndrome, int bank) {
      final int hammingCode = (checkBits & 0xFFFF) >> MemoryErrorLogic.PARITY_BIT_SIZE;
      final int parityBit   = checkBits & 0xFFFF & MemoryErrorLogic.PARITY_BIT;
      return Word16.fromInt(hammingCode << MemoryErrorLogic.HAMMING_CODE_SHIFT | Word16.bitOf(parityError) << MemoryErrorLogic.PARITY_ERROR_SHIFT
            | parityBit << MemoryErrorLogic.PARITY_BIT_SHIFT | syndrome << MemoryErrorLogic.SYNDROME_SHIFT | bank);
   }

   private boolean wakesPARTOn(boolean parityError) {
      return (_mecr & 0xFFFF & ((parityError ? MemoryErrorLogic.SINGLE_BIT_WAKEUP : MemoryErrorLogic.DOUBLE_BIT_WAKEUP) & 0xFFFF)) == 0;
   }

   public MemoryErrorLogic() {
      _noPARTWakeup = new NoPARTWakeup();
      _partWakeup   = _noPARTWakeup;
      _mear         = (short) 0;
      _mesr         = MemoryErrorLogic.NO_ERROR;
      _mecr         = MemoryErrorLogic.ALL_ONES;
      _error        = false;
      _wakesPART    = false;
   }

   public final void connectPARTWakeup(PARTWakeup wakeup) {
      _partWakeup = wakeup;
   }

   public final void reference(int address, int bank, int doubleWord, short checkBits) {
      final int     syndrome    = HammingCode.syndrome(doubleWord, checkBits);
      final boolean parityError = HammingCode.parityError(doubleWord, checkBits);
      final boolean failed      = syndrome != MemoryErrorLogic.NO_SYNDROME || parityError;
      _wakesPART = failed && wakesPARTOn(parityError);
      if (_error) {
         return;
      }
      _mear = Word16.fromInt(address);
      if (failed) {
         _error = true;
         _mesr  = MemoryErrorLogic.errorStatus(checkBits, parityError, syndrome, bank);
      }
   }

   public final void clockWAKEPART() {
      if (_wakesPART) {
         _partWakeup.wakePART();
      }
      _wakesPART = false;
   }

   public final short readMEAR() {
      return _mear;
   }

   public final short readMESR() {
      return Word16.complement(_mesr);
   }

   public final void storeMESR() {
      _mesr  = MemoryErrorLogic.NO_ERROR;
      _error = false;
   }

   public final void storeMECR(short word) {
      _mecr = word;
   }

   public final void bootstrap() {
      _mecr = MemoryErrorLogic.ALL_ONES;
   }

   public final int corrected(int doubleWord, short checkBits) {
      return (_mecr & 0xFFFF & (MemoryErrorLogic.ERROR_CORRECTION & 0xFFFF)) != 0 ? HammingCode.corrected(doubleWord, checkBits) : doubleWord;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeWord(_mear);
      writer.writeWord(_mesr);
      writer.writeWord(_mecr);
      writer.writeBool(_error);
      writer.writeBool(_wakesPART);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _mear      = reader.readWord();
      _mesr      = reader.readWord();
      _mecr      = reader.readWord();
      _error     = reader.readBool();
      _wakesPART = reader.readBool();
   }

   public void dispose() {
   }

}
