#ifndef WhiteNoise_hpp
#define WhiteNoise_hpp


class WhiteNoise {
private:
  static constexpr long long MULTIPLIER = 48271;
  static constexpr long long MODULUS    = 2147483647;

  long long _state;

public:
  explicit WhiteNoise(int seed);

  double next();

};


#endif
