package com.consultar.interim.host.hardwaresound;

import java.util.ArrayList;
import java.util.Arrays;

public class HardwareWaveforms {

   private final Waveform _fans;
   private final Waveform _disk;

   public HardwareWaveforms() {
      _fans = new Waveform(
            new ArrayList<>(Arrays.asList(new Tone(118, -52), new Tone(236, -52), new Tone(554, -56), new Tone(683, -60), new Tone(1092, -60))));
      _disk = new Waveform(new ArrayList<>(
            Arrays.asList(new Tone(25, -44), new Tone(43, -48), new Tone(47, -50), new Tone(100, -54), new Tone(117, -56), new Tone(150, -54))));
   }

   // public HardwareWaveforms(final HardwareWaveforms unused1) { /* no implementation */ }

   // public final HardwareWaveforms operator=(final HardwareWaveforms unused1) { /* no implementation */ }

   public final Waveform fans() {
      return _fans;
   }

   public final Waveform disk() {
      return _disk;
   }

   public void dispose() {
   }

}
