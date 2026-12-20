#ifndef MouseStroke_hpp
#define MouseStroke_hpp


class MouseStroke {
public:
  static const int STILL = 2147483647;

private:
  int _counts;
  int _turnCycles;
  int _cyclesToTurn;

public:
  MouseStroke();

  void add(int counts, int moveCycles, int shortestTurnCycles, int quartersToFirstTurn);

  bool isMoving() const;

  int cyclesToTurn() const;

  void pass(int cycles);

  int turnIfDue();

  void holdOff(int cycles);

};


#endif
