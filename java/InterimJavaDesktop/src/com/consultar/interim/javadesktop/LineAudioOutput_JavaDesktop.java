package com.consultar.interim.javadesktop;

import com.consultar.interim.audio.*;
import com.consultar.interim.host.audio.*;

public class LineAudioOutput_JavaDesktop implements AudioOutput_JavaDesktop {

   public static final int     FRAMES_PER_SECOND = 48000;
   private static final String THREAD_NAME       = "Interim sound";

   private final LockedAudioSink_JavaDesktop _sink = new LockedAudioSink_JavaDesktop(new ResamplingAudioSink(FRAMES_PER_SECOND));
   private final AudioPlayer_JavaDesktop     _player;
   private final Thread                      _thread;

   public LineAudioOutput_JavaDesktop(final PCMLine_JavaDesktop line) {
      _player = new AudioPlayer_JavaDesktop(_sink, line);
      _thread = new Thread(_player, THREAD_NAME);
      _thread.setDaemon(true);
      _thread.setPriority(Thread.MAX_PRIORITY);
   }

   public void play() {
      _thread.start();
   }

   @Override
   public AudioSink sink() {
      return _sink;
   }

   @Override
   public void close() {
      _player.stop();
   }

}
