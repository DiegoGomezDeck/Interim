package com.consultar.altoalan.audio;

import com.consultar.altoalan.memory.IOArea;
import com.consultar.altoalan.timing.CycleClock;
import com.consultar.altoalan.timing.NoCycleClock;

public class AudioDAC implements IOArea {

   private static final int ADDRESS = 0177776;

   private final IOArea _devices;
   private NoAudioSink  _noAudioSink;
   private NoCycleClock _noCycleClock;
   private AudioSink    _audioSink;
   private CycleClock   _clock;

   private static boolean isDAC(int address) {
      return address == AudioDAC.ADDRESS;
   }

   public AudioDAC(IOArea devices) {
      _devices      = devices;
      _noAudioSink  = new NoAudioSink();
      _noCycleClock = new NoCycleClock();
      _audioSink    = _noAudioSink;
      _clock        = _noCycleClock;
   }

   public final void connect(AudioSink audioSink, CycleClock clock) {
      _audioSink = audioSink;
      _clock     = clock;
   }

   @Override
   public short read(int address) {
      return _devices.read(address);
   }

   @Override
   public void write(int address, short word) {
      if (AudioDAC.isDAC(address)) {
         _audioSink.writeSample(_clock.cycles(), word);
      }
      else {
         _devices.write(address, word);
      }
   }

   public void dispose() {
   }

}
