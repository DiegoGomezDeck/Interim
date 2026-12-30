package com.consultar.interim.javadesktop;

import java.util.concurrent.*;

class BlockingPCMLine implements PCMLine_JavaDesktop {

   private final CountDownLatch _written = new CountDownLatch(1);
   private final CountDownLatch _drained = new CountDownLatch(1);
   private final CountDownLatch _closed  = new CountDownLatch(1);
   private final byte[]         _first   = new byte[AudioPlayer_JavaDesktop.BLOCK_FRAMES * SignedPCM16_JavaDesktop.BYTES_PER_FRAME];
   private volatile Thread      _writer  = null;

   @Override
   public void write(final byte[] bytes, final int length) {
      if (_writer == null) {
         System.arraycopy(bytes, 0, _first, 0, length);
         _writer = Thread.currentThread();
         _written.countDown();
      }
      try {
         _drained.await();
      }
      catch (final InterruptedException interrupted) {
         Thread.currentThread().interrupt();
      }
   }

   @Override
   public void close() {
      _closed.countDown();
   }

   void drain() {
      _drained.countDown();
   }

   boolean isClosedInTime() throws InterruptedException {
      return _closed.await(5, TimeUnit.SECONDS);
   }

   byte[] firstBlock() throws InterruptedException {
      if (!_written.await(5, TimeUnit.SECONDS)) {
         throw new AssertionError("nothing was written to the line");
      }
      return _first;
   }

   Thread writer() {
      return _writer;
   }

}
