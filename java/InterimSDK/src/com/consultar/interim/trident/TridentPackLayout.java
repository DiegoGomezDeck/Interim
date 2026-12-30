package com.consultar.interim.trident;

import com.consultar.interim.disk.DiskRecord;
import com.consultar.interim.disk.PackGeometry;

public class TridentPackLayout {

   private static final int WORD_BYTES   = 2;
   private static final int HEADER_BYTES = TridentPackLayout.WORD_BYTES * TridentDrive.HEADER_WORDS;
   private static final int LABEL_BYTES  = TridentPackLayout.WORD_BYTES * TridentDrive.LABEL_WORDS;

   private static int recordOffset(DiskRecord record) {
      switch (record) {
      case HEADER:
         return 0;
      case LABEL:
         return TridentPackLayout.HEADER_BYTES;
      case DATA:
         return TridentPackLayout.HEADER_AND_LABEL_BYTES;
      }
      return 0;
   }

   public static final int SKIPPED_BYTES          = 2;
   public static final int HEADER_AND_LABEL_BYTES = TridentPackLayout.HEADER_BYTES + TridentPackLayout.LABEL_BYTES;
   public static final int DATA_BYTES             = TridentPackLayout.WORD_BYTES * TridentDrive.DATA_WORDS;
   public static final int SECTOR_BYTES           = TridentPackLayout.SKIPPED_BYTES + TridentPackLayout.HEADER_AND_LABEL_BYTES
         + TridentPackLayout.DATA_BYTES;

   public static int imageBytes(final PackGeometry geometry) {
      return geometry.sectorCount() * TridentPackLayout.SECTOR_BYTES;
   }

   public static int offsetInSectorOf(DiskRecord record, int word) {
      return TridentPackLayout.SKIPPED_BYTES + TridentPackLayout.recordOffset(record) + TridentPackLayout.WORD_BYTES * word;
   }

   public void dispose() {
   }

}
