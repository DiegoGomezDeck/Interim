#ifndef AudioSink_hpp
#define AudioSink_hpp


class AudioSink {
public:
  virtual ~AudioSink() {
  }

  virtual void writeSample(unsigned short sample) = 0;

};


#endif
