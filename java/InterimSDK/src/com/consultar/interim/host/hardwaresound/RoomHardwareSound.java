package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.host.audio.SoundSource;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;

public class RoomHardwareSound implements SoundSource {

   private static final double FURTHER_AWAY = -12;

   private final HardwareWaveforms      _waveforms;
   private ArrayList<AltoHardwareSound> _altos;
   private final float                  _furtherAway;
   private int                          _focused;
   private boolean                      _isOn;

   private float loudnessOf(int alto) {
      return alto == _focused ? 1.0f : _furtherAway;
   }

   public RoomHardwareSound(int altos, int framesPerSecond) {
      _waveforms   = new HardwareWaveforms();
      _altos       = new ArrayList<>();
      _furtherAway = SharedConversions.toFloat(SoundMath.decibels(RoomHardwareSound.FURTHER_AWAY));
      _focused     = 0;
      _isOn        = true;
      for (int alto = 0; alto < altos; alto++) {
         _altos.add(new AltoHardwareSound(_waveforms, framesPerSecond));
      }
   }

   // public RoomHardwareSound(final RoomHardwareSound unused1) { /* no implementation */ }

   // public final RoomHardwareSound operator=(final RoomHardwareSound unused1) { /* no implementation */ }

   public void dispose() {
      for (AltoHardwareSound alto : _altos) {
         if (alto != null) {
            alto.dispose();
         }
      }
   }

   public final HardwareNoiseSink noisesOf(int alto) {
      return _altos.get(SharedConversions.toIndex(alto));
   }

   public final void focus(int alto) {
      _focused = alto;
   }

   public final void switchTo(boolean on) {
      _isOn = on;
   }

   public final boolean isOn() {
      return _isOn;
   }

   @Override
   public float nextLevel() {
      float sum = 0;
      for (int alto = 0; alto < SharedConversions.toInt(_altos.size()); alto++) {
         sum += _altos.get(SharedConversions.toIndex(alto)).nextLevel() * loudnessOf(alto);
      }
      return _isOn ? sum : 0;
   }

}
