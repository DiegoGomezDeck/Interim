package com.consultar.interim.javadesktop;

import com.consultar.interim.audio.*;
import com.consultar.interim.host.audio.*;

public class LockedAudioSink_JavaDesktop implements AudioSink {

   private final ResamplingAudioSink _sink;

   public LockedAudioSink_JavaDesktop(final ResamplingAudioSink sink) {
      _sink = sink;
   }

   @Override
   public void dispose() {
   }

   @Override
   public synchronized void writeSample(final long cycle, final short sample) {
      _sink.writeSample(cycle, sample);
   }

   public synchronized void render(final float[] levels, final int frames) {
      for (int frame = 0; frame < frames; frame++) {
         levels[frame] = _sink.nextLevel();
      }
   }

}
