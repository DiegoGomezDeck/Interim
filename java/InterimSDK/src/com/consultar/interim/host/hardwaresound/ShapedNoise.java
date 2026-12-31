package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class ShapedNoise {

   private final BandLevels    _bandLevels;
   private WhiteNoise          _white;
   private ArrayList<BandPass> _bands;
   private ArrayList<BandPass> _edges;
   private ArrayList<Double>   _gains;

   private static double gainFor(double low, double high, int framesPerSecond) {
      final double passed = SoundMath.TURN / 8 * (high - low) / (framesPerSecond / 2.0);
      return Math.sqrt(3 / passed);
   }

   public ShapedNoise(final List<Double> decibels, int seed, int framesPerSecond) {
      _bandLevels = new BandLevels(decibels);
      _white      = new WhiteNoise(seed);
      _bands      = new ArrayList<>();
      _edges      = new ArrayList<>();
      _gains      = new ArrayList<>();
      for (int band = 0; band < SharedConversions.toInt(decibels.size()); band++) {
         final double low  = BandLevels.EDGES.get(SharedConversions.toIndex(band));
         final double high = BandLevels.EDGES.get(SharedConversions.toIndex(band + 1));
         _bands.add(new BandPass(low, high, framesPerSecond));
         _edges.add(new BandPass(low, high, framesPerSecond));
         _gains.add(_bandLevels.level(band) * ShapedNoise.gainFor(low, high, framesPerSecond));
      }
   }

   // public ShapedNoise(final ShapedNoise unused1) { /* no implementation */ }

   // public final ShapedNoise operator=(final ShapedNoise unused1) { /* no implementation */ }

   public void dispose() {
      for (BandPass band : _bands) {
         if (band != null) {
            band.dispose();
         }
      }
      for (BandPass edge : _edges) {
         if (edge != null) {
            edge.dispose();
         }
      }
   }

   public final double next() {
      final double white = _white.next();
      double       sum   = 0;
      for (int band = 0; band < SharedConversions.toInt(_bands.size()); band++) {
         final double passed = _bands.get(SharedConversions.toIndex(band)).next(white);
         sum += _edges.get(SharedConversions.toIndex(band)).next(passed) * _gains.get(SharedConversions.toIndex(band));
      }
      return sum;
   }

}
