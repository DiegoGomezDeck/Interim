package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class BandLevels {

   private ArrayList<Double> _levels;

   public static final List<Double> EDGES = new ArrayList<>(Arrays.asList(125.0, 250.0, 500.0, 1000.0, 2000.0, 4000.0, 8000.0, 11000.0));

   public BandLevels(final List<Double> decibels) {
      _levels = new ArrayList<>();
      for (final double value : decibels) {
         _levels.add(SoundMath.decibels(value));
      }
   }

   public final double level(int band) {
      return _levels.get(SharedConversions.toIndex(band));
   }

   public void dispose() {
   }

}
