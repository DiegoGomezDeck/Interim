package com.consultar.interim.disk;

public class DiabloModel31 implements DiabloModel {

   private static final long SECTOR_NANOSECONDS = 3333333;
   private static final int  WORD_TIMES         = 347;
   private static final long WORD_NANOSECONDS   = DiabloModel31.SECTOR_NANOSECONDS / DiabloModel31.WORD_TIMES;
   private static final int  CYLINDERS          = 203;

   @Override
   public long sectorNanoseconds() {
      return DiabloModel31.SECTOR_NANOSECONDS;
   }

   @Override
   public long wordNanoseconds() {
      return DiabloModel31.WORD_NANOSECONDS;
   }

   @Override
   public int wordTimes() {
      return DiabloModel31.WORD_TIMES;
   }

   @Override
   public int cylinders() {
      return DiabloModel31.CYLINDERS;
   }

   public void dispose() {
   }

}
