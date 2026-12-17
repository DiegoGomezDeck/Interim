package com.consultar.altoalan.audio;

import com.consultar.altoalan.memory.IOArea;

public class AudioDAC implements IOArea {

   private static final int ADDRESS = 0177776;

   private final IOArea _devices;
   private NoAudioSink  _noAudioSink;
   private AudioSink    _audioSink;

   private static boolean isDAC(int address) {
      return address == AudioDAC.ADDRESS;
   }

   public AudioDAC(IOArea devices) {
      _devices     = devices;
      _noAudioSink = new NoAudioSink();
      _audioSink   = _noAudioSink;
   }

   public final void connect(AudioSink audioSink) {
      _audioSink = audioSink;
   }

   @Override
   public short read(int address) {
      return _devices.read(address);
   }

   @Override
   public void write(int address, short word) {
      if (AudioDAC.isDAC(address)) {
         _audioSink.writeSample(word);
      }
      else {
         _devices.write(address, word);
      }
   }

   public void dispose() {
   }

}
