package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.host.audio.FocusLoudness;
import com.consultar.interim.host.audio.SoundSource;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;

public class RoomHardwareSound implements SoundSource {

   private final HardwareWaveforms      _waveforms;
   private ArrayList<AltoHardwareSound> _altos;
   private FocusLoudness                _loudness;
   private boolean                      _isOn;
   private boolean                      _areFansAndMotorsOn;

   public RoomHardwareSound(int altos, int framesPerSecond) {
      _waveforms          = new HardwareWaveforms();
      _altos              = new ArrayList<>();
      _loudness           = new FocusLoudness();
      _isOn               = true;
      _areFansAndMotorsOn = true;
      for (int alto = 0; alto < altos; alto++) {
         _altos.add(new AltoHardwareSound(_waveforms, new AltoVoice(alto), framesPerSecond));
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
      _loudness.focus(alto);
   }

   public final void switchTo(boolean on) {
      _isOn = on;
   }

   public final boolean isOn() {
      return _isOn;
   }

   public final void switchFansAndMotorsTo(boolean on) {
      _areFansAndMotorsOn = on;
      for (AltoHardwareSound alto : _altos) {
         alto.hearFansAndMotors(on);
      }
   }

   public final boolean areFansAndMotorsOn() {
      return _areFansAndMotorsOn;
   }

   @Override
   public float nextLevel() {
      float sum = 0;
      for (int alto = 0; alto < SharedConversions.toInt(_altos.size()); alto++) {
         sum += _altos.get(SharedConversions.toIndex(alto)).nextLevel() * _loudness.of(alto);
      }
      return _isOn ? sum : 0;
   }

}
