#ifndef HyTypeTiming_hpp
#define HyTypeTiming_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class HyTypeTiming {
private:
  static constexpr int WHEEL_START_MICROS     = 18000;
  static constexpr int PETAL_MICROS           = 400;
  static constexpr int WHEEL_SETTLING_MICROS  = 4000;
  static constexpr int HAMMER_MICROS          = 2300;
  static constexpr int WHEEL_RELEASE_MICROS   = HAMMER_MICROS + 1900;
  static constexpr int MOTION_RELEASE_MICROS  = HAMMER_MICROS + 1000;
  static constexpr int RIBBON_ADVANCE_MICROS  = 16000;
  static constexpr int CARRIAGE_START_MICROS  = 10000;
  static constexpr int CARRIAGE_STEP_MICROS   = 489;
  static constexpr int CARRIAGE_SETTLE_MICROS = 2000;
  static constexpr int PAPER_STEP_MICROS      = 5000;
  static constexpr int PAPER_SETTLING_MICROS  = 45000;
  static constexpr int RESTORE_MICROS         = 4000000;

  int       _petal;
  long long _wheelReady;
  long long _carriageReady;
  long long _paperReady;
  long long _motionReleased;
  long long _ribbonAdvanced;
  long long _lastStrike;

  static long long cyclesIn(long long micros);

  static long long wheelMicros(int petals);

  static long long carriageMicros(int displacement);

  static long long paperMicros(int displacement);

public:
  HyTypeTiming();

  HyTypeTiming(const HyTypeTiming&) = delete;

  HyTypeTiming& operator=(const HyTypeTiming&) = delete;

  void rest();

  void restore(long long cycle);

  void moveCarriage(long long cycle, int displacement);

  void feedPaper(long long cycle, int displacement);

  void strike(long long cycle, int character);

  long long lastStrike() const;

  bool isWheelReady(long long cycle) const;

  bool isCarriageReady(long long cycle) const;

  bool isPaperReady(long long cycle) const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
