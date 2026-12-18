#ifndef RealTimePacer_hpp
#define RealTimePacer_hpp


class RealTimePacer {
public:
  static constexpr double MAX_FRAME_MILLIS = 50;

private:
  bool   _started;
  double _previousMillis;
  double _owedCycles;

  double millisSincePreviousFrame(double nowMillis);

  int takeWholeOwedCycles();

public:
  RealTimePacer();

  int cyclesFor(double nowMillis);

};


#endif
