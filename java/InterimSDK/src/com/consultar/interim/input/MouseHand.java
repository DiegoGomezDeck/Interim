package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.system.AltoHardware;
import com.consultar.interim.timing.AltoTiming;

public class MouseHand {

   private static final int MOVE_CYCLES          = AltoTiming.FIELD_CYCLES / 2;
   private static final int SHORTEST_TURN_CYCLES = 2 * AltoTiming.MRT_WAKEUP_CYCLES;
   private static final int X_QUARTERS_TO_TURN   = 1;
   private static final int Y_QUARTERS_TO_TURN   = 3;

   private final AIMMouse  _mouse;
   private MouseStroke     _x;
   private MouseStroke     _y;
   private boolean         _xTurnedLast;
   private NoInputObserver _noObserver;
   private InputObserver   _observer;

   private void turnX() {
      final int dx = _x.turnIfDue(MouseHand.SHORTEST_TURN_CYCLES);
      if (dx != 0) {
         _y.holdOff(AltoTiming.MRT_WAKEUP_CYCLES, dx < 0 ? MouseHand.SHORTEST_TURN_CYCLES : AltoTiming.MRT_WAKEUP_CYCLES);
         _xTurnedLast = true;
         _mouse.move(dx, 0);
      }
   }

   private void turnY() {
      final int dy = _y.turnIfDue(MouseHand.SHORTEST_TURN_CYCLES);
      if (dy != 0) {
         _x.holdOff(dy > 0 ? MouseHand.SHORTEST_TURN_CYCLES : AltoTiming.MRT_WAKEUP_CYCLES, AltoTiming.MRT_WAKEUP_CYCLES);
         _xTurnedLast = false;
         _mouse.move(0, dy);
      }
   }

   public MouseHand(AIMMouse mouse) {
      _mouse       = mouse;
      _x           = new MouseStroke();
      _y           = new MouseStroke();
      _xTurnedLast = false;
      _noObserver  = new NoInputObserver();
      _observer    = _noObserver;
   }

   public final void connect(InputObserver observer) {
      _observer = observer;
   }

   public final void move(int dx, int dy) {
      _observer.inputArrived();
      if (dx != 0) {
         _x.add(dx, MouseHand.MOVE_CYCLES, MouseHand.SHORTEST_TURN_CYCLES, MouseHand.X_QUARTERS_TO_TURN);
      }
      if (dy != 0) {
         _y.add(dy, MouseHand.MOVE_CYCLES, MouseHand.SHORTEST_TURN_CYCLES, MouseHand.Y_QUARTERS_TO_TURN);
      }
   }

   public final boolean isMoving() {
      return _x.isMoving() || _y.isMoving();
   }

   public final boolean isAtRest() {
      return _x.isAtRest() && _y.isAtRest();
   }

   public final int cyclesToTurn() {
      final int x = _x.cyclesToTurn();
      final int y = _y.cyclesToTurn();
      return x < y ? x : y;
   }

   public final void elapse(int cycles) {
      _x.pass(cycles);
      _y.pass(cycles);
      if (_xTurnedLast) {
         turnY();
         turnX();
      }
      else {
         turnX();
         turnY();
      }
   }

   public final void run(AltoHardware machine, int cycles) {
      int left = cycles;
      while (left > 0) {
         final int turn  = cyclesToTurn();
         final int slice = turn < left ? turn : left;
         machine.run(slice);
         elapse(slice);
         left = left - slice;
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("X");
      _x.saveTo(writer);
      writer.closeSection();
      writer.openSection("Y");
      _y.saveTo(writer);
      writer.closeSection();
      writer.writeBool("xTurnedLast", _xTurnedLast);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("X");
      _x.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("Y");
      _y.restoreFrom(reader);
      reader.closeSection();
      _xTurnedLast = reader.readBool("xTurnedLast", _xTurnedLast);
   }

   public void dispose() {
   }

}
