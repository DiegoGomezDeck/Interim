#ifndef NoiseSchedule_hpp
#define NoiseSchedule_hpp


class NoiseSchedule {
private:
  const int _framesPerSecond;
  long long _frame;
  long long _anchorFrame;
  long long _anchorCycle;

  long long framesIn(long long cycles) const;

  long long expectedFrameOf(long long cycle) const;

public:
  explicit NoiseSchedule(int framesPerSecond);

  long long frame() const;

  void advance();

  bool isTooFarAhead(long long cycle) const;

  long long frameOf(long long cycle);

};


#endif
