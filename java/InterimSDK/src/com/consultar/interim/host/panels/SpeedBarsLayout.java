package com.consultar.interim.host.panels;

import com.consultar.interim.shared.SharedConversions;

public class SpeedBarsLayout {

   private static final double BAR_WIDTH = 2;
   private static final double BAR_GAP   = 1;

   private final PageSize  _chart;
   private final SpeedBars _bars;

   private double topOf(double height) {
      return _chart.height() * (1 - height);
   }

   public SpeedBarsLayout(final PageSize chart, final SpeedBars bars) {
      _chart = chart;
      _bars  = bars;
   }

   public final int firstBar() {
      final int fitting = SharedConversions
            .truncated((_chart.width() + SpeedBarsLayout.BAR_GAP) / (SpeedBarsLayout.BAR_WIDTH + SpeedBarsLayout.BAR_GAP));
      return Math.max(0, _bars.size() - fitting);
   }

   public final PageRect barFrame(int bar) {
      final double fromTheEnd = (_bars.size() - bar) * (SpeedBarsLayout.BAR_WIDTH + SpeedBarsLayout.BAR_GAP) - SpeedBarsLayout.BAR_GAP;
      final double top        = topOf(_bars.heightOf(bar));
      return new PageRect(_chart.width() - fromTheEnd, top, SpeedBarsLayout.BAR_WIDTH, _chart.height() - top);
   }

   public final double averageY() {
      return topOf(_bars.averageHeightFrom(firstBar()));
   }

   public void dispose() {
   }

}
