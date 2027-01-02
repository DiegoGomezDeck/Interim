package com.consultar.interim.disk;

public class NoSeekObserver implements SeekObserver {

   @Override
   public void seekStarted(long unused1, DiskUnit unused2, final DiabloModel unused3, int unused4, int unused5) {
   }

   public void dispose() {
   }

}
