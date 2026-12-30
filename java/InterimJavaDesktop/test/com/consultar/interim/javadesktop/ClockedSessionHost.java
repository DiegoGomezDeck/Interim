package com.consultar.interim.javadesktop;

import com.consultar.interim.host.activity.*;
import com.consultar.interim.host.session.*;

class ClockedSessionHost implements InterimSessionHost {

   private double _nowMillis = 0;

   void setNowMillis(final double nowMillis) {
      _nowMillis = nowMillis;
   }

   @Override
   public void dispose() {
   }

   @Override
   public double nowMillis() {
      return _nowMillis;
   }

   @Override
   public void showFrame() {
   }

   @Override
   public void showSpeed(final Speed speed) {
   }

   @Override
   public void showActivity(final AltoHardwareActivity activity, final boolean halted) {
   }

   @Override
   public void showHalt(final String reason, final long cycles) {
   }

   @Override
   public void pagePrinted(final PrintTray tray) {
   }

}
