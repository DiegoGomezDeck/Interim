package com.consultar.interim.input;

import com.consultar.interim.cpu.Mouse;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class AIMMouse implements Mouse {

   private int _xPhase;
   private int _yPhase;
   private int _previousLines;

   private static int turned(int phase, int counts) {
      return ((phase - counts) % MousePROM.PHASES + MousePROM.PHASES) % MousePROM.PHASES;
   }

   private int lines() {
      return MousePROM.linesOf(_yPhase, MousePROM.Y_A_LINES) | MousePROM.linesOf(_xPhase, MousePROM.X_A_LINES);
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
      writer.writeInt("xPhase", _xPhase);
      writer.writeInt("yPhase", _yPhase);
      writer.writeInt("previousLines", _previousLines);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _xPhase        = reader.readInt("xPhase", _xPhase);
      _yPhase        = reader.readInt("yPhase", _yPhase);
      _previousLines = reader.readInt("previousLines", _previousLines);
   }

   public void dispose() {
   }

}
