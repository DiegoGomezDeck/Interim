package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.session.*;

class AltoViewSpy implements AltoView_JavaDesktop {

   final List<String>  titles = new ArrayList<>();
   final List<Boolean> powers = new ArrayList<>();

   int    frames = 0;
   int    sheets = 0;
   int    speeds = 0;
   Speed  speed  = null;
   String halt   = null;

   String title() {
      return titles.get(titles.size() - 1);
   }

   @Override
   public void showFrame() {
      frames++;
   }

   @Override
   public void showTitle(final String title) {
      titles.add(title);
   }

   @Override
   public void showPower(final boolean on) {
      powers.add(on);
   }

   @Override
   public void showSheets(final int sheets) {
      this.sheets = sheets;
   }

   @Override
   public void showSpeed(final Speed measured) {
      speeds++;
      speed = measured;
   }

   @Override
   public void showHalt(final String reason, final long cycles) {
      halt = reason + " at " + cycles;
   }

}
