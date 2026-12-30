package com.consultar.interim.javadesktop;

import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.session.*;

public class AltoTitle_JavaDesktop {

   private static final String UNMEASURED = "";

   private final String    _label;
   private final SpeedBars _bars            = new SpeedBars();
   private String          _figure          = UNMEASURED;
   private boolean         _isBelowRealTime = false;

   public AltoTitle_JavaDesktop(final String label) {
      _label = label;
   }

   public String label() {
      return _label;
   }

   public SpeedBars bars() {
      return _bars;
   }

   public String figure() {
      return _figure;
   }

   public boolean isBelowRealTime() {
      return _isBelowRealTime;
   }

   public boolean isMeasured() {
      return _bars.size() > 0;
   }

   public void showSpeed(final Speed speed) {
      _bars.add(speed);
      _figure          = SpeedText.ratio(speed);
      _isBelowRealTime = speed.isBelowRealTime();
   }

   public void clearSpeed() {
      _bars.clear();
      _figure          = UNMEASURED;
      _isBelowRealTime = false;
   }

}
