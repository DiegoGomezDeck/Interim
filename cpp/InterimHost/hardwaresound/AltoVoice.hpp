#ifndef AltoVoice_hpp
#define AltoVoice_hpp


class AltoVoice {
private:
  static constexpr int    SEEDS_BETWEEN_ALTOS = 10007;
  static constexpr double GOLDEN_RATIO        = 0.618033988749895;
  static constexpr double WIDEST_PACE         = 0.01;

  const int _alto;

  double share() const;

public:
  explicit AltoVoice(int alto);

  int seedFrom(int seed) const;

  double firstTurn() const;

  double pace() const;

};


#endif
