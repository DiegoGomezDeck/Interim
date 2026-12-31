#ifndef NoiseBurst_hpp
#define NoiseBurst_hpp


class NoiseBurst {
private:
  const long long _firstFrame;
  const double    _framesPerSecond;

  double secondsAt(long long frame) const;

protected:
  virtual double loudnessAt(double second) const = 0;

  virtual double seconds() const = 0;

public:
  NoiseBurst(long long firstFrame, int framesPerSecond);

  virtual ~NoiseBurst() {
  }

  double loudness(long long frame) const;

  bool isOver(long long frame) const;

};


#endif
