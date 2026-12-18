#ifndef AudioActivity_hpp
#define AudioActivity_hpp


class AudioActivity {
private:
  int _samples;

public:
  AudioActivity();

  int samples() const;

  void countSample();

  void clear();

};


#endif
