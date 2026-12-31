package com.consultar.interim.activity;

import com.consultar.interim.audio.AudioSink;

public class CountingAudioSink implements AudioSink {

   private final AudioSink     _sink;
   private final AudioActivity _activity;

   public CountingAudioSink(AudioSink sink, AudioActivity activity) {
      _sink     = sink;
      _activity = activity;
   }

   @Override
   public void writeSample(long cycle, short sample) {
      _sink.writeSample(cycle, sample);
      _activity.countSample(sample);
   }

   public void dispose() {
   }

}
