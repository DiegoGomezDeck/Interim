#ifndef PlaybackClock_hpp
#define PlaybackClock_hpp


class PlaybackClock {
private:
  const long long _cycleUnits;
  long long       _cycle;
  long long       _units;

public:
  explicit PlaybackClock(int framesPerSecond);

  long long cycle() const;

  void advance();

  void moveTo(long long cycle);

};


#endif
