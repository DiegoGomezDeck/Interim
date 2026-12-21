package com.consultar.interim.input;

import com.consultar.interim.cpu.Mouse;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class MouseMotion implements Mouse {

   private static final int NO_MOTION = 0;

   private MouseMoves    _moves;
   private MouseMovement _currentMove;
   private boolean       _hasCurrentMove;
   private boolean       _yTurn;
   private int           _pollCounter;

   private void startNextMove() {
      _currentMove.start(_moves.firstDX(), _moves.firstDY());
      _moves.removeFirst();
      _hasCurrentMove = true;
   }

   private boolean isStepDue() {
      return _pollCounter % _currentMove.pollRate() == 0;
   }

   private int alternateStep() {
      final boolean stepsY = _yTurn;
      _yTurn = !_yTurn;
      return stepsY ? _currentMove.stepY() : _currentMove.stepX();
   }

   private int step() {
      if (_currentMove.isDiagonal()) {
         return alternateStep();
      }
      if (_currentMove.movesX()) {
         return _currentMove.stepX();
      }
      if (_currentMove.movesY()) {
         return _currentMove.stepY();
      }
      return MouseMotion.NO_MOTION;
   }

   private int stepCurrentMove() {
      final int bits = step();
      _hasCurrentMove = !_currentMove.isDone();
      return bits;
   }

   public MouseMotion() {
      _moves          = new MouseMoves();
      _currentMove    = new MouseMovement();
      _hasCurrentMove = false;
      _yTurn          = false;
      _pollCounter    = 0;
   }

   public final void move(int dx, int dy) {
      _moves.add(dx, dy);
   }

   @Override
   public int readMouse() {
      if (!_hasCurrentMove && !_moves.isEmpty()) {
         startNextMove();
      }
      final int bits = _hasCurrentMove && isStepDue() ? stepCurrentMove() : MouseMotion.NO_MOTION;
      _pollCounter++;
      return bits;
   }

   public final void saveTo(SnapshotWriter writer) {
      _moves.saveTo(writer);
      _currentMove.saveTo(writer);
      writer.writeBool(_hasCurrentMove);
      writer.writeBool(_yTurn);
      writer.writeInt(_pollCounter);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _moves.restoreFrom(reader);
      _currentMove.restoreFrom(reader);
      _hasCurrentMove = reader.readBool();
      _yTurn          = reader.readBool();
      _pollCounter    = reader.readInt();
   }

   public void dispose() {
   }

}
