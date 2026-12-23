package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class MouseStroke {

   public static final int  STILL    = 2147483647;
   private static final int QUARTERS = 4;

   private int _counts;
   private int _turnCycles;
   private int _cyclesToTurn;
   private int _cyclesToMinus;
   private int _cyclesToPlus;

   private static int larger(int cycles, int otherCycles) {
      return cycles > otherCycles ? cycles : otherCycles;
   }

   public MouseStroke() {
      _counts        = 0;
      _turnCycles    = 0;
      _cyclesToTurn  = MouseStroke.STILL;
      _cyclesToMinus = 0;
      _cyclesToPlus  = 0;
   }

   public final void add(int counts, int moveCycles, int shortestTurnCycles, int quartersToFirstTurn) {
      _counts = _counts + counts;
      if (_counts == 0) {
         _cyclesToTurn = MouseStroke.STILL;
         return;
      }
      final int distance = _counts < 0 ? -_counts : _counts;
      final int spread   = moveCycles / distance;
      _turnCycles   = spread > shortestTurnCycles ? spread : shortestTurnCycles;
      _cyclesToTurn = _turnCycles * quartersToFirstTurn / MouseStroke.QUARTERS;
   }

   public final boolean isMoving() {
      return _counts != 0;
   }

   public final boolean isAtRest() {
      return !isMoving() && _cyclesToMinus == 0 && _cyclesToPlus == 0;
   }

   public final int cyclesToTurn() {
      return MouseStroke.larger(_cyclesToTurn, _counts < 0 ? _cyclesToMinus : _cyclesToPlus);
   }

   public final void pass(int cycles) {
      _cyclesToMinus = MouseStroke.larger(_cyclesToMinus - cycles, 0);
      _cyclesToPlus  = MouseStroke.larger(_cyclesToPlus - cycles, 0);
      if (_counts != 0) {
         _cyclesToTurn = _cyclesToTurn - cycles;
      }
   }

   public final int turnIfDue(int shortestTurnCycles) {
      if (_counts == 0 || cyclesToTurn() > 0) {
         return 0;
      }
      final int count = _counts < 0 ? -1 : 1;
      _counts       = _counts - count;
      _cyclesToTurn = _counts == 0 ? MouseStroke.STILL : _cyclesToTurn + _turnCycles;
      holdOff(shortestTurnCycles, shortestTurnCycles);
      return count;
   }

   public final void holdOff(int minusCycles, int plusCycles) {
      _cyclesToMinus = MouseStroke.larger(_cyclesToMinus, minusCycles);
      _cyclesToPlus  = MouseStroke.larger(_cyclesToPlus, plusCycles);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt("counts", _counts);
      writer.writeInt("turnCycles", _turnCycles);
      writer.writeInt("cyclesToTurn", _cyclesToTurn);
      writer.writeInt("cyclesToMinus", _cyclesToMinus);
      writer.writeInt("cyclesToPlus", _cyclesToPlus);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _counts        = reader.readInt("counts", _counts);
      _turnCycles    = reader.readInt("turnCycles", _turnCycles);
      _cyclesToTurn  = reader.readInt("cyclesToTurn", _cyclesToTurn);
      _cyclesToMinus = reader.readInt("cyclesToMinus", _cyclesToMinus);
      _cyclesToPlus  = reader.readInt("cyclesToPlus", _cyclesToPlus);
   }

   public void dispose() {
   }

}
