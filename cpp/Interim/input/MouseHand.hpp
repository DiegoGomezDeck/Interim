#ifndef MouseHand_hpp
#define MouseHand_hpp

#include "input/AIMMouse.hpp"
#include "input/InputObserver.hpp"
#include "input/MouseStroke.hpp"
#include "input/NoInputObserver.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/AltoHardware.hpp"
#include "timing/AltoTiming.hpp"


class MouseHand {
private:
  static const int MOVE_CYCLES          = AltoTiming::FIELD_CYCLES / 2;
  static const int SHORTEST_TURN_CYCLES = 2 * AltoTiming::MRT_WAKEUP_CYCLES;
  static const int X_QUARTERS_TO_TURN   = 1;
  static const int Y_QUARTERS_TO_TURN   = 3;

  AIMMouse* const _mouse;
  MouseStroke     _x;
  MouseStroke     _y;
  bool            _xTurnedLast;
  NoInputObserver _noObserver;
  InputObserver*  _observer;

  void turnX();

  void turnY();

public:
  explicit MouseHand(AIMMouse* mouse);

  void connect(InputObserver* observer);

  void move(int dx, int dy);

  bool isMoving() const;

  bool isAtRest() const;

  int cyclesToTurn() const;

  void elapse(int cycles);

  void run(AltoHardware* machine, int cycles);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
