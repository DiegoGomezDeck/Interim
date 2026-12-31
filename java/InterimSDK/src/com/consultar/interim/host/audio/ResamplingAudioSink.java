package com.consultar.interim.host.audio;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.timing.AltoTiming;

public class ResamplingAudioSink implements AudioSink, SoundSource {

   public static final int    QUEUE_SAMPLES   = 1 << 15;
   public static final long   LATENCY_CYCLES  = AltoTiming.CYCLES_PER_SECOND / 10;
   public static final long   MAX_LEAD_CYCLES = AltoTiming.CYCLES_PER_SECOND / 4;
   private static final short SILENCE         = (short) 0100000;
   private static final float MID_SCALE       = 32768.0f;

   private AudioSampleQueue _queue;
   private PlaybackClock    _clock;
   private short            _sample;

   private boolean isLate(long cycle) {
      return cycle < _clock.cycle();
   }

   private boolean isTooFarAhead(long cycle) {
      return cycle > _clock.cycle() + ResamplingAudioSink.MAX_LEAD_CYCLES;
   }

   private void holdSamplesUntil(long cycle) {
      while (!_queue.isEmpty() && _queue.first().cycle() <= cycle) {
         _sample = _queue.first().sample();
         _queue.removeFirst();
      }
   }

   public static float level(short sample) {
      return ((float) (sample & 0xFFFF) - ResamplingAudioSink.MID_SCALE) / ResamplingAudioSink.MID_SCALE;
   }

   public ResamplingAudioSink(int framesPerSecond) {
      _queue  = new AudioSampleQueue(ResamplingAudioSink.QUEUE_SAMPLES);
      _clock  = new PlaybackClock(framesPerSecond);
      _sample = ResamplingAudioSink.SILENCE;
   }

   @Override
   public void writeSample(long cycle, short sample) {
      if (isLate(cycle) || isTooFarAhead(cycle)) {
         _clock.moveTo(cycle - ResamplingAudioSink.LATENCY_CYCLES);
      }
      _queue.removeStoredAfter(cycle);
      _queue.add(cycle, sample);
   }

   @Override
   public float nextLevel() {
      holdSamplesUntil(_clock.cycle());
      _clock.advance();
      return ResamplingAudioSink.level(_sample);
   }

   public void dispose() {
   }

}
