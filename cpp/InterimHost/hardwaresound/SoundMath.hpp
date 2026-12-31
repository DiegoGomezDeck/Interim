#ifndef SoundMath_hpp
#define SoundMath_hpp


class SoundMath {
public:
  static constexpr double TURN = 6.283185307179586;

  static double decibels(double value);

  static double fall(double seconds, double fallSeconds);

};


#endif
