package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.disk.SeekObserver;

public class SeekNoises implements SeekObserver {

   private HardwareNoiseSink _noises;

   public SeekNoises(HardwareNoiseSink noises) {
      _noises = noises;
   }

   public final void connect(HardwareNoiseSink noises) {
      _noises = noises;
   }

   @Override
   public void seekStarted(long cycle, DiskUnit unused2, int from, int to) {
      _noises.writeNoise(cycle, HardwareNoise.SEEK, Math.abs(to - from));
   }

   public void dispose() {
   }

}
