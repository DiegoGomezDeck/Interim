#ifndef Speed_hpp
#define Speed_hpp


class Speed {
private:
  long long _cycles;
  double    _millis;
  int       _frames;
  double    _frameMillis;

public:
  Speed(long long cycles, double millis, int frames, double frameMillis);

  Speed(const Speed& other);

  Speed& operator=(const Speed& other) = default;

  void measure(long long cycles, double millis, int frames, double frameMillis);

  long long cycles() const;

  double millis() const;

  double cyclesPerSecond() const;

  double realTimeRatio() const;

  bool isBelowRealTime() const;

  double millisPerFrame() const;

};


#endif
