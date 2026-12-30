package com.consultar.interim.disk;

public class DiabloPackLayout {

   private static final int WORD_BYTES    = 2;
   private static final int SKIPPED_BYTES = 2;
   private static final int HEADER_BYTES  = DiabloPackLayout.WORD_BYTES * DiabloDrive.HEADER_WORDS;
   private static final int LABEL_BYTES   = DiabloPackLayout.WORD_BYTES * DiabloDrive.LABEL_WORDS;
   private static final int DATA_BYTES    = DiabloPackLayout.WORD_BYTES * DiabloDrive.DATA_WORDS;

   private static int recordOffset(DiskRecord record) {
      switch (record) {
      case HEADER:
         return 0;
      case LABEL:
         return DiabloPackLayout.HEADER_BYTES;
      case DATA:
         return DiabloPackLayout.HEADER_BYTES + DiabloPackLayout.LABEL_BYTES;
      }
      return 0;
   }

   public static final int SECTOR_BYTES   = DiabloPackLayout.SKIPPED_BYTES + DiabloPackLayout.HEADER_BYTES + DiabloPackLayout.LABEL_BYTES
         + DiabloPackLayout.DATA_BYTES;
   public static final int CYLINDER_BYTES = DiskAddress.CYLINDER_PAGES * DiabloPackLayout.SECTOR_BYTES;

   public static boolean isWholeCylinders(int bytes) {
      return bytes > 0 && bytes % DiabloPackLayout.CYLINDER_BYTES == 0;
   }

   public static PackGeometry geometryOf(int bytes) {
      return new PackGeometry(bytes / DiabloPackLayout.CYLINDER_BYTES, DiskAddress.HEADS, DiskAddress.TRACK_SECTORS);
   }

   public static int offsetOf(int cylinder, int head, int sector, DiskRecord record, int word) {
      return DiskAddress.vdaOf(cylinder, head, sector) * DiabloPackLayout.SECTOR_BYTES + DiabloPackLayout.SKIPPED_BYTES
            + DiabloPackLayout.recordOffset(record) + DiabloPackLayout.WORD_BYTES * word;
   }

   public void dispose() {
   }

}
