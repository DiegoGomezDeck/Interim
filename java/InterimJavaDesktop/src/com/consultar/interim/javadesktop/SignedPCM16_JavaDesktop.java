package com.consultar.interim.javadesktop;

import javax.sound.sampled.*;

public class SignedPCM16_JavaDesktop {

   public static final int    BYTES_PER_FRAME = 2;
   private static final int   BITS            = 16;
   private static final int   CHANNELS        = 1;
   private static final float FULL_SCALE      = 32768.0f;
   private static final int   HIGHEST         = Short.MAX_VALUE;
   private static final int   LOWEST          = Short.MIN_VALUE;
   private static final int   BYTE_BITS       = 8;

   private static int sampleOf(final float level) {
      return Math.clamp(Math.round(level * FULL_SCALE), LOWEST, HIGHEST);
   }

   public static AudioFormat formatAt(final int framesPerSecond) {
      return new AudioFormat(framesPerSecond, BITS, CHANNELS, true, false);
   }

   public static void write(final float[] levels, final int frames, final byte[] bytes) {
      for (int frame = 0; frame < frames; frame++) {
         final int sample = sampleOf(levels[frame]);
         bytes[frame * BYTES_PER_FRAME]     = (byte) sample;
         bytes[frame * BYTES_PER_FRAME + 1] = (byte) (sample >> BYTE_BITS);
      }
   }

}
