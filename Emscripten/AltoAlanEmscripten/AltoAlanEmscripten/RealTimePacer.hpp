#ifndef RealTimePacer_hpp
#define RealTimePacer_hpp


class RealTimePacer {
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
