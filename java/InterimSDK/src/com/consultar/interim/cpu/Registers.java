package com.consultar.interim.cpu;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class Registers {

   private static final int R_COUNT = 32;
   private static final int S_BANKS = 8;
   private static final int S_COUNT = Registers.S_BANKS * Registers.R_COUNT;

   private short[] _r = new short[32];
   private short[] _s = new short[256];
   private short   _t;
   private short   _l;
   private short   _m;
   private short   _ir;
   private boolean _aluc0;
   private boolean _skip;
   private boolean _carry;

   public Registers() {
      _t     = (short) 0;
      _l     = (short) 0;
      _m     = (short) 0;
      _ir    = (short) 0;
      _aluc0 = false;
      _skip  = false;
      _carry = false;
      for (int rsel = 0; rsel < Registers.R_COUNT; rsel++) {
         _r[rsel] = (short) 0;
      }
      for (int s = 0; s < Registers.S_COUNT; s++) {
         _s[s] = (short) 0;
      }
   }

   public final short r(int rsel) {
      return _r[rsel];
   }

   public final void loadR(int rsel, short word) {
      _r[rsel] = word;
   }

   public final short s(int bank, int rsel) {
      return _s[bank * Registers.R_COUNT + rsel];
   }

   public final void loadS(int bank, int rsel, short word) {
      _s[bank * Registers.R_COUNT + rsel] = word;
   }

   public final short t() {
      return _t;
   }

   public final void loadT(short word) {
      _t = word;
   }

   public final short l() {
      return _l;
   }

   public final void loadL(short word) {
      _l = word;
   }

   public final short m() {
      return _m;
   }

   public final void loadM(short word) {
      _m = word;
   }

   public final short ir() {
      return _ir;
   }

   public final void loadIR(short word) {
      _ir = word;
   }

   public final boolean aluc0() {
      return _aluc0;
   }

   public final void loadALUC0(boolean carry) {
      _aluc0 = carry;
   }

   public final boolean skip() {
      return _skip;
   }

   public final void loadSKIP(boolean skip) {
      _skip = skip;
   }

   public final boolean carry() {
      return _carry;
   }

   public final void loadCARRY(boolean carry) {
      _carry = carry;
   }

   public final void saveTo(SnapshotWriter writer) {
      for (int rsel = 0; rsel < Registers.R_COUNT; rsel++) {
         writer.writeWord(_r[rsel]);
      }
      for (int s = 0; s < Registers.S_COUNT; s++) {
         writer.writeWord(_s[s]);
      }
      writer.writeWord(_t);
      writer.writeWord(_l);
      writer.writeWord(_m);
      writer.writeWord(_ir);
      writer.writeBool(_aluc0);
      writer.writeBool(_skip);
      writer.writeBool(_carry);
   }

   public final void restoreFrom(SnapshotReader reader) {
      for (int rsel = 0; rsel < Registers.R_COUNT; rsel++) {
         _r[rsel] = reader.readWord();
      }
      for (int s = 0; s < Registers.S_COUNT; s++) {
         _s[s] = reader.readWord();
      }
      _t     = reader.readWord();
      _l     = reader.readWord();
      _m     = reader.readWord();
      _ir    = reader.readWord();
      _aluc0 = reader.readBool();
      _skip  = reader.readBool();
      _carry = reader.readBool();
   }

   public void dispose() {
   }

}
