package com.consultar.interim.javadesktop;

import com.consultar.interim.audio.*;

public class NoAudioOutput_JavaDesktop implements AudioOutput_JavaDesktop {

   private final NoAudioSink _sink = new NoAudioSink();

   @Override
   public AudioSink sink() {
      return _sink;
   }

   @Override
   public void close() {
   }

}
