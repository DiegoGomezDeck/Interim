package com.consultar.altoalan.audio;

public class NoAudioSink implements AudioSink {

   @Override
   public void writeSample(long cycle, short sample) {
   }

   public void dispose() {
   }

}
