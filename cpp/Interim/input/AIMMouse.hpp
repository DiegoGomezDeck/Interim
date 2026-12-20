#ifndef AIMMouse_hpp
#define AIMMouse_hpp

#include "cpu/Mouse.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class AIMMouse : public Mouse {
private:
  static const int PHASES    = 4;
  static const int Y_A_LINES = 0;
  static const int X_A_LINES = 4;

  int _xPhase;
  int _yPhase;
  int _previousLines;

  static int turned(int phase, int counts);

  static int linesOf(int phase, int firstA);

  int lines() const;

public:
  AIMMouse();

  void move(int dx, int dy);

  int readMouse();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
