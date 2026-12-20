#ifndef MousePROM_hpp
#define MousePROM_hpp


class MousePROM {
private:
  static const int PHASES    = 4;
  static const int MOVES     = 3;
  static const int Y_A_LINES = 0;
  static const int X_A_LINES = 4;

  static const int CODES[MOVES * MOVES];

  static int lineAt(int address, int a);

  static int phaseAt(int address, int firstA);

  static int moveAt(int address, int firstA);

public:
  static int read(int address);

};


#endif
