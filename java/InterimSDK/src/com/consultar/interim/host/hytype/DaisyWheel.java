package com.consultar.interim.host.hytype;

public class DaisyWheel {

   private static final int FIRST  = 040;
   private static int[]     PETALS = { 2, 68, 70, 46, 44, 47, 69, 54, 60, 58, 61, 45, 3, 43, 5, 66, 37, 33, 34, 35, 36, 38, 39, 40, 41, 42, 12, 31,
         57, 48, 50, 65, 62, 11, 8, 10, 22, 15, 9, 24, 17, 20, 29, 28, 21, 6, 19, 18, 26, 27, 13, 14, 16, 23, 30, 4, 32, 25, 7, 53, 63, 51, 64, 55,
         56, 84, 78, 79, 76, 83, 89, 74, 87, 85, 72, 93, 77, 71, 82, 80, 90, 92, 81, 88, 86, 91, 73, 0, 75, 94, 95, 49, 59, 67, 52, 1 };

   private static int glyphOf(int character) {
      return (character < DaisyWheel.FIRST ? 'w' : character) - DaisyWheel.FIRST;
   }

   public static final int WIDTH      = DaisyWheelGlyphs.WIDTH;
   public static final int HEIGHT     = DaisyWheelGlyphs.HEIGHT;
   public static final int BASELINE   = DaisyWheelGlyphs.BASELINE;
   public static final int ZERO_PETAL = 0;

   public static int petalOf(int character) {
      return DaisyWheel.PETALS[DaisyWheel.glyphOf(character)];
   }

   public static int petalsBetween(int from, int to) {
      final int petals = Math.abs(to - from);
      return Math.min(petals, DaisyWheelGlyphs.COUNT - petals);
   }

   public static boolean hasInk(int character, int row, int column) {
      return ((DaisyWheelGlyphs.ROWS[DaisyWheel.glyphOf(character)][row] >>> (DaisyWheel.WIDTH - 1 - column)) & 1) != 0;
   }

   public void dispose() {
   }

}
