#ifndef MouseStroke_hpp
#define MouseStroke_hpp


class MouseStroke {
public:
  static const int STILL = 2147483647;

private:
  int _counts;
  int _turnCycles;
  int _cyclesToTurn;
  int _cyclesToMinus;
  int _cyclesToPlus;

public:
  MouseStroke();

  void add(int counts, int moveCycles, int shortestTurnCycles, int quartersToFirstTurn);

  bool isMoving() const;

  int cyclesToTurn() const;

  void pass(int cycles);

  int turnIfDue(int shortestTurnCycles);

  void holdOff(int minusCycles, int plusCycles);

};


#endif
