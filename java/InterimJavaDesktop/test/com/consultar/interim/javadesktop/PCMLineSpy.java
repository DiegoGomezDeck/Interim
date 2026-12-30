package com.consultar.interim.javadesktop;

class PCMLineSpy implements PCMLine_JavaDesktop {

   final byte[] lastBytes;
   int          lastLength = 0;
   int          writes     = 0;
   int          closes     = 0;

   PCMLineSpy(final int capacity) {
      lastBytes = new byte[capacity];
   }

   @Override
   public void write(final byte[] bytes, final int length) {
      System.arraycopy(bytes, 0, lastBytes, 0, length);
      lastLength = length;
      writes++;
   }

   @Override
   public void close() {
      closes++;
   }

}
