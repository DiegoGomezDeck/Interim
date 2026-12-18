package com.consultar.altoalan.audio;

public interface AudioSink {

   void dispose();

   void writeSample(long cycle, short sample);

}
