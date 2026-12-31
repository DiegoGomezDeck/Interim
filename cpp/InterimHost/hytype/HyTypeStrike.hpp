#ifndef HyTypeStrike_hpp
#define HyTypeStrike_hpp


class HyTypeStrike {
private:
  double _across;
  double _down;

public:
  HyTypeStrike(double across, double down);

  double across() const;

  double down() const;

};


#endif
