package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.host.activity.*;
import com.consultar.interim.host.session.*;

class InterimSessionHostSpy implements InterimSessionHost {

   static final double DRAW_MILLIS = 4;

   final List<String>  shown        = new ArrayList<>();
   final List<Speed>   speeds       = new ArrayList<>();
   final List<Boolean> drive0Loaded   = new ArrayList<>();
   final List<Boolean> drive1Loaded   = new ArrayList<>();
   final List<Boolean> trident0Loaded = new ArrayList<>();
   final List<Boolean> trident1Loaded = new ArrayList<>();
   final List<Integer> frameCycles    = new ArrayList<>();

   String haltReason = null;
   long   haltCycles = -1;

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
      shown.add("frame");
      _nowMillis += DRAW_MILLIS;
   }

   @Override
   public void showSpeed(final Speed speed) {
      shown.add("speed");
      speeds.add(speed);
   }

   @Override
   public void showActivity(final AltoHardwareActivity activity, final boolean halted) {
      shown.add(halted ? "activity halted" : "activity");
      drive0Loaded.add(activity.lights(DiskUnit.DP0).isLoaded());
      drive1Loaded.add(activity.lights(DiskUnit.DP1).isLoaded());
      trident0Loaded.add(activity.tridentLights(0).isLoaded());
      trident1Loaded.add(activity.tridentLights(1).isLoaded());
      frameCycles.add(activity.frameCycles());
   }

   @Override
   public void showHalt(final String reason, final long cycles) {
      shown.add("halt");
      haltReason = reason;
      haltCycles = cycles;
   }

   @Override
   public void pagePrinted(final PrintTray tray) {
   }

}
