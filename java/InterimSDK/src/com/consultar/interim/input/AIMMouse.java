package com.consultar.interim.input;

import com.consultar.interim.cpu.Mouse;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class AIMMouse implements Mouse {

   private static final int PHASES    = 4;
   private static final int Y_A_LINES = 0;
   private static final int X_A_LINES = 4;

   private int _xPhase;
   private int _yPhase;
   private int _previousLines;

   private static int turned(int phase, int counts) {
      return ((phase - counts) % AIMMouse.PHASES + AIMMouse.PHASES) % AIMMouse.PHASES;
   }

   private static int linesOf(int phase, int firstA) {
      final int line1 = phase == 1 || phase == 2 ? 1 : 0;
      final int line2 = phase >= 2 ? 1 : 0;
      return (line1 << firstA) | (line2 << (firstA + 2));
   }

   private int lines() {
      return AIMMouse.linesOf(_yPhase, AIMMouse.Y_A_LINES) | AIMMouse.linesOf(_xPhase, AIMMouse.X_A_LINES);
   }

   public AIMMouse() {
      _xPhase        = 0;
      _yPhase        = 0;
      _previousLines = 0;
   }

   public final void move(int dx, int dy) {
      _xPhase = AIMMouse.turned(_xPhase, dx);
      _yPhase = AIMMouse.turned(_yPhase, dy);
   }

   @Override
   public int readMouse() {
      final int current = lines();
      final int code    = MousePROM.read(current | (_previousLines << 1));
      _previousLines = current;
      return code;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt(_xPhase);
      writer.writeInt(_yPhase);
      writer.writeInt(_previousLines);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _xPhase        = reader.readInt();
      _yPhase        = reader.readInt();
      _previousLines = reader.readInt();
   }

   public void dispose() {
   }

}
