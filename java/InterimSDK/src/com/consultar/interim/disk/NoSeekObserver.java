package com.consultar.interim.disk;

public class NoSeekObserver implements SeekObserver {

   @Override
   public void seekStarted(long unused1, DiskUnit unused2, int unused3, int unused4) {
   }

   public void dispose() {
   }

}
