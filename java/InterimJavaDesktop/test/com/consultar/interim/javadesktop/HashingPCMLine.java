package com.consultar.interim.javadesktop;

class HashingPCMLine implements PCMLine_JavaDesktop {

   private static final int FNV_OFFSET = 0x811C9DC5;
   private static final int FNV_PRIME  = 0x01000193;

   int  hash           = FNV_OFFSET;
   long frames         = 0;
   long soundingFrames = 0;

   @Override
   public void write(final byte[] bytes, final int length) {
      for (int index = 0; index < length; index += SignedPCM16_JavaDesktop.BYTES_PER_FRAME) {
         soundingFrames += bytes[index] != 0 || bytes[index + 1] != 0 ? 1 : 0;
         hash = (hash ^ (bytes[index] & 0xFF)) * FNV_PRIME;
         hash = (hash ^ (bytes[index + 1] & 0xFF)) * FNV_PRIME;
         frames++;
      }
   }

   @Override
   public void close() {
   }

}
