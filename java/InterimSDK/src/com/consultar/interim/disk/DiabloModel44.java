package com.consultar.interim.disk;

public class DiabloModel44 implements DiabloModel {

   private static final long SECTOR_NANOSECONDS = 2083333;
   private static final long WORD_NANOSECONDS   = 5800;
   private static final int  CYLINDERS          = 406;
   public static final int   WORD_TIMES         = 359;

   @Override
   public long sectorNanoseconds() {
      return DiabloModel44.SECTOR_NANOSECONDS;
   }

   @Override
   public long wordNanoseconds() {
      return DiabloModel44.WORD_NANOSECONDS;
   }

   @Override
   public int wordTimes() {
      return DiabloModel44.WORD_TIMES;
   }

   @Override
   public int cylinders() {
      return DiabloModel44.CYLINDERS;
   }

   public void dispose() {
   }

}
