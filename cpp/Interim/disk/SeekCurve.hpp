#ifndef SeekCurve_hpp
#define SeekCurve_hpp


class SeekCurve {
private:
  const long long _settlingNanoseconds;
  const long long _nanosecondsPerRootTrack;
  const long long _nanosecondsPerTrack;

  static long long squareRoot(long long number);

public:
  SeekCurve(long long settlingNanoseconds, long long nanosecondsPerRootTrack, long long nanosecondsPerTrack);

  long long nanoseconds(int tracks) const;

};


#endif
