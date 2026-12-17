package com.consultar.altoalan.disk;

import com.consultar.altoalan.words.Word16;

public class DiabloDrive {

   public static final int    WORD_TIMES    = 347;
   private static final int   HEADER_SYNC   = 44;
   private static final int   HEADER_WORDS  = 2;
   private static final int   LABEL_SYNC    = 58;
   private static final int   LABEL_WORDS   = 8;
   private static final int   DATA_SYNC     = 78;
   private static final int   DATA_WORDS    = 256;
   private static final short SYNC_WORD     = (short) 1;
   private static final short CHECKSUM_SEED = (short) 0521;
   private static final short NO_WORD       = (short) 0;

   private DiskPack _pack;
   private int      _cylinder;
   private int      _head;
   private int      _sector;
   private short[]  _words = new short[347];

   private void loadSector() {
      if (!isLoaded()) {
         return;
      }
      loadRecord(DiskRecord.HEADER, DiabloDrive.HEADER_SYNC, DiabloDrive.HEADER_WORDS);
      loadRecord(DiskRecord.LABEL, DiabloDrive.LABEL_SYNC, DiabloDrive.LABEL_WORDS);
      loadRecord(DiskRecord.DATA, DiabloDrive.DATA_SYNC, DiabloDrive.DATA_WORDS);
   }

   private void loadRecord(DiskRecord record, int sync, int words) {
      int checksum = DiabloDrive.CHECKSUM_SEED & 0xFFFF;
      _words[sync] = DiabloDrive.SYNC_WORD;
      for (int index = 0; index < words; index++) {
         final short word = _pack.read(_cylinder, _head, _sector, record, words - 1 - index);
         _words[sync + 1 + index]  = word;
         checksum                 ^= word & 0xFFFF;
      }
      _words[sync + 1 + words] = Word16.fromInt(checksum);
   }

   public DiabloDrive() {
      _pack     = null;
      _cylinder = 0;
      _head     = 0;
      _sector   = 0;
      for (int wordTime = 0; wordTime < DiabloDrive.WORD_TIMES; wordTime++) {
         _words[wordTime] = DiabloDrive.NO_WORD;
      }
   }

   public final void loadPack(DiskPack pack) {
      _pack = pack;
      loadSector();
   }

   public final boolean isLoaded() {
      return _pack != null;
   }

   public final int cylinders() {
      return _pack.cylinders();
   }

   public final int cylinder() {
      return _cylinder;
   }

   public final void stepTowards(int cylinder) {
      if (_cylinder < cylinder) {
         _cylinder++;
      }
      else if (_cylinder > cylinder) {
         _cylinder--;
      }
      loadSector();
   }

   public final void selectHead(int head) {
      _head = head;
      loadSector();
   }

   public final void selectSector(int sector) {
      _sector = sector;
      loadSector();
   }

   public final short read(int wordTime) {
      return isLoaded() ? _words[wordTime] : DiabloDrive.NO_WORD;
   }

   public void dispose() {
   }

}
