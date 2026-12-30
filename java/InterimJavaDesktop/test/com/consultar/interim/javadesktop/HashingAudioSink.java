package com.consultar.interim.javadesktop;

import com.consultar.interim.audio.*;

class HashingAudioSink implements AudioSink {

   private static final int FNV_OFFSET  = 0x811C9DC5;
   private static final int FNV_PRIME   = 0x01000193;
   private static final int CYCLE_BYTES = 8;
   private static final int BYTE_BITS   = 8;

   private final AudioSink _sink;

   int  hash    = FNV_OFFSET;
   long samples = 0;

   HashingAudioSink(final AudioSink sink) {
      _sink = sink;
   }

   @Override
   public void dispose() {
   }

   @Override
   public void writeSample(final long cycle, final short sample) {
      for (int index = 0; index < CYCLE_BYTES; index++) {
         hash = (hash ^ (int) ((cycle >> (BYTE_BITS * index)) & 0xFF)) * FNV_PRIME;
      }
      hash = (hash ^ (sample & 0xFF)) * FNV_PRIME;
      hash = (hash ^ ((sample >> BYTE_BITS) & 0xFF)) * FNV_PRIME;
      samples++;
      _sink.writeSample(cycle, sample);
   }

}
