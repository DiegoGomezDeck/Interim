package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.dover.SheetObserver;

public class SheetNoises implements SheetObserver {

   private HardwareNoiseSink _noises;

   public SheetNoises(HardwareNoiseSink noises) {
      _noises = noises;
   }

   public final void connect(HardwareNoiseSink noises) {
      _noises = noises;
   }

   @Override
   public void sheetFed(long cycle) {
      _noises.writeNoise(cycle, HardwareNoise.SHEET, 1);
   }

   public void dispose() {
   }

}
