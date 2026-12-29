#ifndef StampedSample_hpp
#define StampedSample_hpp


class StampedSample {
private:
  long long      _cycle;
  unsigned short _sample;

public:
  StampedSample(long long cycle, unsigned short sample);

  void restamp(long long cycle, unsigned short sample);

  long long cycle() const;

  unsigned short sample() const;

};


#endif
