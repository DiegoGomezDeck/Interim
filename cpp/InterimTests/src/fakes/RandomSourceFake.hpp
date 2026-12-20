#ifndef RandomSourceFake_hpp
#define RandomSourceFake_hpp

#include "session/RandomSource.hpp"


class RandomSourceFake : public RandomSource {
private:
  const int _drawn;
  int       _bound;

public:
  explicit RandomSourceFake(int drawn) :
    _drawn(drawn),
    _bound(0)
  {
  }

  int below(int bound) override {
    _bound = bound;
    return _drawn;
  }

  int bound() const {
    return _bound;
  }

};


#endif
