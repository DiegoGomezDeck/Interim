package com.consultar.interim.host.hardwaresound;

public class NoHardwareNoiseSink implements HardwareNoiseSink {

   @Override
   public void writeNoise(long unused1, HardwareNoise unused2, int unused3) {
   }

   public void dispose() {
   }

}
