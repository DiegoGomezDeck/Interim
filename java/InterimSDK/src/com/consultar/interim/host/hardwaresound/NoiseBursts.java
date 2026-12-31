package com.consultar.interim.host.hardwaresound;

import java.util.ArrayList;
import java.util.List;

public class NoiseBursts {

   private ShapedNoise           _noise;
   private ArrayList<NoiseBurst> _bursts;

   private void forgetThoseOver(long frame) {
      while (!_bursts.isEmpty() && _bursts.get(GlobalMembersNoiseBursts.OLDEST).isOver(frame)) {
         if (_bursts.get(GlobalMembersNoiseBursts.OLDEST) != null) {
            _bursts.get(GlobalMembersNoiseBursts.OLDEST).dispose();
         }
         _bursts.remove(GlobalMembersNoiseBursts.OLDEST);
      }
   }

   public NoiseBursts(final List<Double> decibels, int seed, int framesPerSecond) {
      _noise  = new ShapedNoise(decibels, seed, framesPerSecond);
      _bursts = new ArrayList<>();
   }

   // public NoiseBursts(final NoiseBursts unused1) { /* no implementation */ }

   // public final NoiseBursts operator=(final NoiseBursts unused1) { /* no implementation */ }

   public void dispose() {
      forgetAll();
   }

   public final void forgetAll() {
      for (NoiseBurst burst : _bursts) {
         if (burst != null) {
            burst.dispose();
         }
      }
      _bursts.clear();
   }

   public final void add(NoiseBurst burst) {
      _bursts.add(burst);
   }

   public final double next(long frame) {
      if (_bursts.isEmpty()) {
         return 0;
      }
      double loudness = 0;
      for (NoiseBurst burst : _bursts) {
         loudness += burst.loudness(frame);
      }
      forgetThoseOver(frame);
      return _noise.next() * loudness;
   }

}
