package com.consultar.interim.host.hardwaresound;

public interface HardwareNoiseSink {

   void dispose();

   void writeNoise(long cycle, HardwareNoise noise, int size);

}
