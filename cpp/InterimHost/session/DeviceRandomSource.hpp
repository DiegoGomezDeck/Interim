#ifndef DeviceRandomSource_hpp
#define DeviceRandomSource_hpp

#include "session/RandomSource.hpp"

#include <random>


class DeviceRandomSource : public RandomSource {
private:
  std::mt19937 _engine;

public:
  DeviceRandomSource();

  int below(int bound) override;

};


#endif
