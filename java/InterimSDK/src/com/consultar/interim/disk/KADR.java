package com.consultar.interim.disk;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class KADR {

   private static final short       BUS_8_TO_13  = (short) 0374;
   private static final short       A36_A37      = (short) 0377;
   private static final short       RECNO_0      = (short) 01;
   private static final short       RECNO_1      = (short) 02;
   private static final int         READ_ACTION  = 0;
   private static final int         CHECK_ACTION = 1;
   private static final int         RWC_READ     = 0;
   private static final int         RWC_CHECK    = 2;
   private static final int         RWC_WRITE    = 3;
   private static final int         RECORD_SHIFT = 2;
   private static final int         NEXT_08      = 2;
   private static final int         NEXT_09      = 1;
   private static final Word16Field C_8_TO_9     = new Word16Field(6, 2);
   private static final Word16Field C_14         = new Word16Field(1, 1);

   private short   _word;
   private int     _record;
   private boolean _dataTransfer;

   public KADR() {
      _word         = (short) 0;
      _record       = 0;
      _dataTransfer = false;
   }

   public final void load(short bus) {
      _word         = Word16.fromInt(bus & 0xFFFF & (KADR.BUS_8_TO_13 & 0xFFFF));
      _record       = 0;
      _dataTransfer = !KADR.C_14.isSetIn(bus);
   }

   public final boolean xfrdat() {
      return _dataTransfer;
   }

   public final int rwc() {
      final int action = KADR.C_8_TO_9.extractFrom(_word);
      if (action == KADR.READ_ACTION) {
         return KADR.RWC_READ;
      }
      return action == KADR.CHECK_ACTION ? KADR.RWC_CHECK : KADR.RWC_WRITE;
   }

   public final boolean isWrite() {
      return rwc() == KADR.RWC_WRITE;
   }

   public final int recno() {
      return ((_word & 0xFFFF & (KADR.RECNO_0 & 0xFFFF)) != 0 ? KADR.NEXT_08 : 0)
            | ((_word & 0xFFFF & (KADR.RECNO_1 & 0xFFFF)) != 0 ? KADR.NEXT_09 : 0);
   }

   public final void increcno() {
      final short recno1 = (short) ((_word & 0xFFFF & (KADR.RECNO_0 & 0xFFFF)) != 0 ? KADR.RECNO_1 & 0xFFFF : 0);
      final short recno0 = (short) ((_word & 0xFFFF & (KADR.RECNO_1 & 0xFFFF)) != 0 ? 0 : KADR.RECNO_0 & 0xFFFF);
      _word = Word16.fromInt((Word16.shiftLeft(_word, KADR.RECORD_SHIFT) & 0xFFFF & (KADR.A36_A37 & 0xFFFF)) | recno1 & 0xFFFF | recno0 & 0xFFFF);
      _record++;
   }

   public final boolean hasRecord() {
      return _record <= DiskRecord.DATA.getValue();
   }

   public final DiskRecord record() {
      return DiskRecord.forValue(_record);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeWord("KADR", _word);
      writer.writeInt("record", _record);
      writer.writeBool("dataTransfer", _dataTransfer);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _word         = reader.readWord("KADR", _word);
      _record       = reader.readInt("record", _record);
      _dataTransfer = reader.readBool("dataTransfer", _dataTransfer);
   }

   public void dispose() {
   }

}
