package com.consultar.interim.trident;

import com.consultar.interim.disk.DiskRecord;

public class TridentGeometry {

   public static final int             HEADER_WORDS = 2;
   public static final int             LABEL_WORDS  = 10;
   public static final int             DATA_WORDS   = 1024;
   public static final TridentGeometry T80          = new TridentGeometry(815, 5, 9);
   public static final TridentGeometry T300         = new TridentGeometry(815, 19, 9);

   private int _cylinders;
   private int _heads;
   private int _sectors;

   public TridentGeometry(int cylinders, int heads, int sectors) {
      _cylinders = cylinders;
      _heads     = heads;
      _sectors   = sectors;
   }

   public static int wordsOf(DiskRecord record) {
      if (record == DiskRecord.HEADER) {
         return TridentGeometry.HEADER_WORDS;
      }
      if (record == DiskRecord.LABEL) {
         return TridentGeometry.LABEL_WORDS;
      }
      return TridentGeometry.DATA_WORDS;
   }

   public final int cylinders() {
      return _cylinders;
   }

   public final int heads() {
      return _heads;
   }

   public final int sectors() {
      return _sectors;
   }

   public final int sectorIndex(int cylinder, int head, int sector) {
      return (cylinder * _heads + head) * _sectors + sector;
   }

   public final int sectorCount() {
      return _cylinders * _heads * _sectors;
   }

   public void dispose() {
   }

}
