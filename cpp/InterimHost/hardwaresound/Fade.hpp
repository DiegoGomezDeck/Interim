#ifndef Fade_hpp
#define Fade_hpp


class Fade {
private:
  const double _frames;
  double       _loudness;

public:
  Fade(double loudness, double seconds, int framesPerSecond);

  double next(bool isHeard);

};


#endif
