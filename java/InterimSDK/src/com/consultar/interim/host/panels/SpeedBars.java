package com.consultar.interim.host.panels;

import com.consultar.interim.host.session.Speed;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;

public class SpeedBars {

   private static final int    BARS      = 40;
   private static final int    OLDEST    = 0;
   private static final double REAL_TIME = 1;

   private ArrayList<Speed> _speeds;

   private Speed speedOf(int bar) {
      return _speeds.get(SharedConversions.toIndex(bar));
   }

   public SpeedBars() {
      _speeds = new ArrayList<>();
   }

   public final void add(final Speed speed) {
      _speeds.add(new Speed(speed));
      if (size() > SpeedBars.BARS) {
         _speeds.remove(SpeedBars.OLDEST);
      }
   }

   public final void clear() {
      _speeds.clear();
   }

   public final int size() {
      return SharedConversions.toInt(_speeds.size());
   }

   public final double heightOf(int bar) {
      return Math.min(speedOf(bar).realTimeRatio(), SpeedBars.REAL_TIME);
   }

   public final boolean isBelowRealTime(int bar) {
      return speedOf(bar).isBelowRealTime();
   }

   public final double averageHeightFrom(int first) {
      if (first >= size()) {
         return 0;
      }
      double heights = 0;
      for (int bar = first; bar < size(); bar++) {
         heights += heightOf(bar);
      }
      return heights / (size() - first);
   }

   public void dispose() {
   }

}
