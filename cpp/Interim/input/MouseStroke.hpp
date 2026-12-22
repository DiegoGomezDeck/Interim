#ifndef MouseStroke_hpp
#define MouseStroke_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MouseStroke {
public:
  static const int STILL = 2147483647;

private:
  static const int QUARTERS = 4;

  int _counts;
  int _turnCycles;
  int _cyclesToTurn;
  int _cyclesToMinus;
  int _cyclesToPlus;

  static int larger(int cycles, int otherCycles);

public:
  MouseStroke();

  void add(int counts, int moveCycles, int shortestTurnCycles, int quartersToFirstTurn);

  bool isMoving() const;

  bool isAtRest() const;

  int cyclesToTurn() const;

  void pass(int cycles);

  int turnIfDue(int shortestTurnCycles);

  void holdOff(int minusCycles, int plusCycles);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
