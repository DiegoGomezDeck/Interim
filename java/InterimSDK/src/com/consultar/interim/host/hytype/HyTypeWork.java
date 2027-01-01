package com.consultar.interim.host.hytype;

import java.util.ArrayList;
import java.util.List;

public class HyTypeWork {

   private double                  _across;
   private double                  _down;
   private boolean                 _isAtWork;
   private boolean                 _hasNewSheet;
   private ArrayList<HyTypeStrike> _strikes;

   public HyTypeWork() {
      _across      = 0;
      _down        = 0;
      _isAtWork    = false;
      _hasNewSheet = false;
      _strikes     = new ArrayList<>();
   }

   public final void carriageAt(double across) {
      _across   = across;
      _isAtWork = true;
   }

   public final void paperAt(double down) {
      _down     = down;
      _isAtWork = true;
   }

   public final void takeNewSheet() {
      _strikes.clear();
      _hasNewSheet = true;
      _isAtWork    = true;
   }

   public final void struck() {
      _strikes.add(new HyTypeStrike(_across, _down));
      _isAtWork = true;
   }

   public final void recover(final List<HyTypeStrike> strikes) {
      for (final HyTypeStrike strike : strikes) {
         _strikes.add(strike);
      }
      _hasNewSheet = !strikes.isEmpty();
   }

   public final void startFrame() {
      _strikes.clear();
      _hasNewSheet = false;
      _isAtWork    = false;
   }

   public final boolean isAtWork() {
      return _isAtWork;
   }

   public final boolean hasNewSheet() {
      return _hasNewSheet;
   }

   public final boolean isToShow() {
      return _isAtWork || _hasNewSheet;
   }

   public final double across() {
      return _across;
   }

   public final double down() {
      return _down;
   }

   public final List<HyTypeStrike> strikes() {
      return _strikes;
   }

   public void dispose() {
   }

}
