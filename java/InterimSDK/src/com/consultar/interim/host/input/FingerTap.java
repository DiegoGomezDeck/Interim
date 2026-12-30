package com.consultar.interim.host.input;

import com.consultar.interim.input.MouseButton;

public class FingerTap {

   public static final int MOST_FINGERS = 3;

   public static MouseButton buttonOf(int fingers) {
      switch (fingers) {
         case 1:
            return MouseButton.RED;
         case 2:
            return MouseButton.BLUE;
         case FingerTap.MOST_FINGERS:
            return MouseButton.YELLOW;
         default:
            return null;
      }
   }

   public void dispose() {
   }

}
