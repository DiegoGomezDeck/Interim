package com.consultar.interim.host.hardwaresound;

import java.util.ArrayList;
import java.util.List;

public class HardwareNoiseBatch implements HardwareNoiseSink {

   private ArrayList<Long>          _cycles;
   private ArrayList<HardwareNoise> _noises;
   private ArrayList<Integer>       _sizes;

   public HardwareNoiseBatch() {
      _cycles = new ArrayList<>();
      _noises = new ArrayList<>();
      _sizes  = new ArrayList<>();
   }

   @Override
   public void writeNoise(long cycle, HardwareNoise noise, int size) {
      _cycles.add(cycle);
      _noises.add(noise);
      _sizes.add(size);
   }

   public final boolean isEmpty() {
      return _cycles.isEmpty();
   }

   public final List<Long> cycles() {
      return _cycles;
   }

   public final List<HardwareNoise> noises() {
      return _noises;
   }

   public final List<Integer> sizes() {
      return _sizes;
   }

   public final void clear() {
      _cycles.clear();
      _noises.clear();
      _sizes.clear();
   }

   public void dispose() {
   }

}
