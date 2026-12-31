package com.consultar.interim.host.audio;

import com.consultar.interim.host.hardwaresound.SoundMath;
import com.consultar.interim.shared.SharedConversions;

public class FocusLoudness {

   private static final double OTHERS = -3;

   private final float _others;
   private int         _focused;

   public FocusLoudness() {
      _others  = SharedConversions.toFloat(SoundMath.decibels(FocusLoudness.OTHERS));
      _focused = 0;
   }

   public final void focus(int alto) {
      _focused = alto;
   }

   public final float of(int alto) {
      return alto == _focused ? 1.0f : _others;
   }

   public void dispose() {
   }

}
