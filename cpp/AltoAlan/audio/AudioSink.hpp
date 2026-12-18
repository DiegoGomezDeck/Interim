#ifndef AudioSink_hpp
#define AudioSink_hpp


class AudioSink {
public:
  virtual ~AudioSink() {
  }

  virtual void writeSample(long long cycle, unsigned short sample) = 0;

};


#endif
