package com.consultar.interim.host.hytype;

public class DaisyWheel {

   private static final int FIRST = 040;

   private static int petalOf(int character) {
      return (character < DaisyWheel.FIRST ? 'w' : character) - DaisyWheel.FIRST;
   }

   public static final int WIDTH    = DaisyWheelGlyphs.WIDTH;
   public static final int HEIGHT   = DaisyWheelGlyphs.HEIGHT;
   public static final int BASELINE = DaisyWheelGlyphs.BASELINE;

   public static boolean hasInk(int character, int row, int column) {
      return ((DaisyWheelGlyphs.ROWS[DaisyWheel.petalOf(character)][row] >>> (DaisyWheel.WIDTH - 1 - column)) & 1) != 0;
   }

   public void dispose() {
   }

}
