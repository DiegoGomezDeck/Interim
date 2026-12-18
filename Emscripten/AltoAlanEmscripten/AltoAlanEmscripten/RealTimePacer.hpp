#ifndef RealTimePacer_hpp
#define RealTimePacer_hpp


class RealTimePacer {
private:
  bool   _started;
  double _previousMillis;

public:
  RealTimePacer();

  int cyclesFor(double nowMillis);

};


#endif
