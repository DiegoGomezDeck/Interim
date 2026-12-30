package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.assertEquals;

import com.consultar.interim.host.audio.ResamplingAudioSink;
import org.junit.jupiter.api.Test;

class ResamplingAudioSinkTest {

   private static final int SAMPLES = 1000;

   private long             _cycle;

   @Test
   void makesNoObjectForTheSamplesItIsGivenAndPlays() {
      final ResamplingAudioSink sink = new ResamplingAudioSink(48000);
      assertEquals(0, ThreadAllocation.allocatedBytesOf(() -> {
         for (int sample = 0; sample < SAMPLES; sample++) {
            _cycle += 400;
            sink.writeSample(_cycle, (short) sample);
            sink.nextLevel();
         }
      }));
   }

}
