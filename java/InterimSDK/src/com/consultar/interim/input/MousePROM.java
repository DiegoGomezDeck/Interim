package com.consultar.interim.input;

public class MousePROM {

   public static final int  PHASES    = 4;
   public static final int  Y_A_LINES = 0;
   public static final int  X_A_LINES = 4;
   private static final int Y_MINUS   = 1;
   private static final int Y_PLUS    = 2;
   private static final int X_MINUS   = 3;
   private static final int X_PLUS    = 6;

   private static int lineAt(int address, int a) {
      return (address >> a) & 1;
   }

   private static int phaseAt(int address, int firstA) {
      final int line1 = MousePROM.lineAt(address, firstA);
      final int line2 = MousePROM.lineAt(address, firstA + 2);
      return line2 == 0 ? line1 : 3 - line1;
   }

   private static int moveAt(int address, int firstA) {
      final int current  = MousePROM.phaseAt(address, firstA);
      final int previous = MousePROM.phaseAt(address, firstA + 1);
      final int edges    = (current - previous + MousePROM.PHASES) % MousePROM.PHASES;
      if (edges == 1) {
         return -1;
      }
      return edges == MousePROM.PHASES - 1 ? 1 : 0;
   }

   private static int codeOf(int move, int minus, int plus) {
      if (move < 0) {
         return minus;
      }
      return move > 0 ? plus : 0;
   }

   public static int linesOf(int phase, int firstA) {
      final int line1 = phase == 1 || phase == 2 ? 1 : 0;
      final int line2 = phase >= 2 ? 1 : 0;
      return (line1 << firstA) | (line2 << (firstA + 2));
   }

   public static int read(int address) {
      return MousePROM.codeOf(MousePROM.moveAt(address, MousePROM.X_A_LINES), MousePROM.X_MINUS, MousePROM.X_PLUS)
            + MousePROM.codeOf(MousePROM.moveAt(address, MousePROM.Y_A_LINES), MousePROM.Y_MINUS, MousePROM.Y_PLUS);
   }

   public void dispose() {
   }

}
