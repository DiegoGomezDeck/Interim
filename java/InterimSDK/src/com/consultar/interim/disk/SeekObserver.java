package com.consultar.interim.disk;

public interface SeekObserver {

   void dispose();

   void seekStarted(long cycle, DiskUnit unit, final DiabloModel model, int from, int to);

}
