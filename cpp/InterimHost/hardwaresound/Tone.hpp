#ifndef Tone_hpp
#define Tone_hpp


class Tone {
private:
  int    _harmonic;
  double _decibels;

public:
  Tone(int harmonic, double decibels);

  double at(double turn) const;

};


#endif
