package com.consultar.interim.audio;

public interface AudioSink {

   void dispose();

   void writeSample(long cycle, short sample);

}
