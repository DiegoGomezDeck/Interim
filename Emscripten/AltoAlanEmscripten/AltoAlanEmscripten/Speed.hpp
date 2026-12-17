#ifndef Speed_hpp
#define Speed_hpp


class Speed {
private:
  long long _cycles;
  double    _millis;

public:
  Speed(long long cycles, double millis);

  double cyclesPerSecond() const;

  double realTimeRatio() const;

};


#endif
