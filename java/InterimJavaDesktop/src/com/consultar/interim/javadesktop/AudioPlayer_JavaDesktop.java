package com.consultar.interim.javadesktop;

public class AudioPlayer_JavaDesktop implements Runnable {

   public static final int BLOCK_FRAMES = 512;

   private final LockedAudioSink_JavaDesktop _sink;
   private final PCMLine_JavaDesktop         _line;
   private final float[]                     _levels    = new float[BLOCK_FRAMES];
   private final byte[]                      _bytes     = new byte[BLOCK_FRAMES * SignedPCM16_JavaDesktop.BYTES_PER_FRAME];
   private volatile boolean                  _isStopped = false;

   public AudioPlayer_JavaDesktop(final LockedAudioSink_JavaDesktop sink, final PCMLine_JavaDesktop line) {
      _sink = sink;
      _line = line;
   }

   public void playBlock() {
      _sink.render(_levels, BLOCK_FRAMES);
      SignedPCM16_JavaDesktop.write(_levels, BLOCK_FRAMES, _bytes);
      _line.write(_bytes, _bytes.length);
   }

   public void stop() {
      _isStopped = true;
   }

   @Override
   public void run() {
      while (!_isStopped) {
         playBlock();
      }
      _line.close();
   }

}
