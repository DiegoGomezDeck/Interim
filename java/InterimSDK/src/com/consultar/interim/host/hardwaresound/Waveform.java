package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class Waveform {

   private static final int POINTS = 1 << 15;

   private ArrayList<Double> _points;

   public Waveform(final List<Tone> tones) {
      _points = new ArrayList<>();
      for (int point = 0; point < Waveform.POINTS; point++) {
         double sum = 0;
         for (final Tone tone : tones) {
            sum += tone.at((double) point / Waveform.POINTS);
         }
         _points.add(sum);
      }
   }

   public final double at(double turn) {
      return _points.get(SharedConversions.toIndex(SharedConversions.truncated(turn * Waveform.POINTS)));
   }

   public void dispose() {
   }

}
