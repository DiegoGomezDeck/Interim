#ifndef AudioActivity_hpp
#define AudioActivity_hpp


class AudioActivity {
private:
  int _samples;
  int _lowest;
  int _highest;

public:
  AudioActivity();

  int samples() const;

  int swing() const;

  void countSample(unsigned short sample);

  void clear();

};


#endif
