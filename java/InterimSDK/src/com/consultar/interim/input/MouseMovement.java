package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class MouseMovement {

   private static final int Y_MINUS          = 1;
   private static final int Y_PLUS           = 2;
   private static final int X_MINUS          = 3;
   private static final int X_PLUS           = 6;
   private static final int POLLS_PER_SECOND = 13000;
   private static final int MOVES_PER_SECOND = 60;
   private static final int MOVE_POLLS       = MouseMovement.POLLS_PER_SECOND / MouseMovement.MOVES_PER_SECOND;

   private int _xSteps;
   private int _ySteps;
   private int _dx;
   private int _dy;
   private int _pollRate;

   private static int sign(int value) {
      if (value > 0) {
         return 1;
      }
      if (value < 0) {
         return -1;
      }
      return 0;
   }

   private static int magnitude(int value) {
      return value < 0 ? -value : value;
   }

   private static boolean isPollRateWithin(int pollRate, int squaredDistance) {
      final int stepPolls     = MouseMovement.MOVES_PER_SECOND * pollRate;
      final int distancePolls = MouseMovement.POLLS_PER_SECOND - stepPolls;
      return distancePolls >= 0 && squaredDistance <= distancePolls * distancePolls / (stepPolls * stepPolls);
   }

   private static int pollRateFor(int xSteps, int ySteps) {
      if (xSteps >= MouseMovement.MOVE_POLLS || ySteps >= MouseMovement.MOVE_POLLS) {
         return 1;
      }
      final int squaredDistance = xSteps * xSteps + ySteps * ySteps;
      int       pollRate        = 1;
      while (MouseMovement.isPollRateWithin(pollRate + 1, squaredDistance)) {
         pollRate++;
      }
      return pollRate;
   }

   public MouseMovement() {
      _xSteps   = 0;
      _ySteps   = 0;
      _dx       = 0;
      _dy       = 0;
      _pollRate = 1;
   }

   public final void start(int dx, int dy) {
      _xSteps   = MouseMovement.magnitude(dx);
      _ySteps   = MouseMovement.magnitude(dy);
      _dx       = MouseMovement.sign(dx);
      _dy       = MouseMovement.sign(dy);
      _pollRate = MouseMovement.pollRateFor(_xSteps, _ySteps);
   }

   public final int pollRate() {
      return _pollRate;
   }

   public final boolean isDone() {
      return _xSteps == 0 && _ySteps == 0;
   }

   public final boolean isDiagonal() {
      return _dx != 0 && _dy != 0;
   }

   public final boolean movesX() {
      return _dx != 0;
   }

   public final boolean movesY() {
      return _dy != 0;
   }

   public final int stepX() {
      final int code = _dx > 0 ? MouseMovement.X_PLUS : MouseMovement.X_MINUS;
      _xSteps--;
      if (_xSteps == 0) {
         _dx = 0;
      }
      return code;
   }

   public final int stepY() {
      final int code = _dy > 0 ? MouseMovement.Y_PLUS : MouseMovement.Y_MINUS;
      _ySteps--;
      if (_ySteps == 0) {
         _dy = 0;
      }
      return code;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt(_xSteps);
      writer.writeInt(_ySteps);
      writer.writeInt(_dx);
      writer.writeInt(_dy);
      writer.writeInt(_pollRate);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _xSteps   = reader.readInt();
      _ySteps   = reader.readInt();
      _dx       = reader.readInt();
      _dy       = reader.readInt();
      _pollRate = reader.readInt();
   }

   public void dispose() {
   }

}
