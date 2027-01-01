package com.consultar.interim.host.audio;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.audio.NoAudioSink;
import com.consultar.interim.utilityport.UtilityPortDevice;

public class Loudspeaker implements UtilityPortDevice {

   public static final short  PUSHED    = (short) 0120000;
   private static final short AT_REST   = (short) 0100000;
   private static final int   UTILOUT_9 = 0000100;

   private NoAudioSink _noAudioSink;
   private AudioSink   _audioSink;
   private boolean     _isPushed;

   public Loudspeaker() {
      _noAudioSink = new NoAudioSink();
      _audioSink   = _noAudioSink;
      _isPushed    = false;
   }

   // public Loudspeaker(final Loudspeaker unused1) { /* no implementation */ }

   // public final Loudspeaker operator=(final Loudspeaker unused1) { /* no implementation */ }

   public final void connect(AudioSink audioSink) {
      _audioSink = audioSink;
   }

   @Override
   public void outputLatched(long cycle, short word) {
      final boolean isPushed = (word & 0xFFFF & Loudspeaker.UTILOUT_9) != 0;
      if (isPushed != _isPushed) {
         _isPushed = isPushed;
         _audioSink.writeSample(cycle, isPushed ? Loudspeaker.PUSHED : Loudspeaker.AT_REST);
      }
   }

   @Override
   public short inputLines(long cycle) {
      return UtilityPortDevice.UNDRIVEN;
   }

   public void dispose() {
   }

}
