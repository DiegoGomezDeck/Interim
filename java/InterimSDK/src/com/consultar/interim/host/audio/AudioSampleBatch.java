package com.consultar.interim.host.audio;

import com.consultar.interim.audio.AudioSink;
import java.util.ArrayList;
import java.util.List;

public class AudioSampleBatch implements AudioSink {

   private ArrayList<Long>  _cycles;
   private ArrayList<Short> _samples;

   public AudioSampleBatch() {
      _cycles  = new ArrayList<>();
      _samples = new ArrayList<>();
   }

   @Override
   public void writeSample(long cycle, short sample) {
      _cycles.add(cycle);
      _samples.add(sample);
   }

   public final boolean isEmpty() {
      return _cycles.isEmpty();
   }

   public final List<Long> cycles() {
      return _cycles;
   }

   public final List<Short> samples() {
      return _samples;
   }

   public final void clear() {
      _cycles.clear();
      _samples.clear();
   }

   public void dispose() {
   }

}
