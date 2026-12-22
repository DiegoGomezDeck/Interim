#ifndef MousePROM_hpp
#define MousePROM_hpp


class MousePROM {
public:
  static const int PHASES    = 4;
  static const int Y_A_LINES = 0;
  static const int X_A_LINES = 4;

private:
  static const int Y_MINUS = 1;
  static const int Y_PLUS  = 2;
  static const int X_MINUS = 3;
  static const int X_PLUS  = 6;

  static int lineAt(int address, int a);

  static int phaseAt(int address, int firstA);

  static int moveAt(int address, int firstA);

  static int codeOf(int move, int minus, int plus);

public:
  static int linesOf(int phase, int firstA);

  static int read(int address);

};


#endif
