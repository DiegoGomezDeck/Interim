package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.disk.DiabloModel;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.disk.SeekObserver;

public class SeekNoises implements SeekObserver {

   private HardwareNoiseSink _noises;

   private static HardwareNoise noiseOf(final DiabloModel model) {
      return model.cylinders() == DiabloModel.MODEL_44.cylinders() ? HardwareNoise.DIABLO_44_SEEK : HardwareNoise.SEEK;
   }

   public SeekNoises(HardwareNoiseSink noises) {
      _noises = noises;
   }

   public final void connect(HardwareNoiseSink noises) {
      _noises = noises;
   }

   @Override
   public void seekStarted(long cycle, DiskUnit unused2, final DiabloModel model, int from, int to) {
      _noises.writeNoise(cycle, SeekNoises.noiseOf(model), Math.abs(to - from));
   }

   public void dispose() {
   }

}
