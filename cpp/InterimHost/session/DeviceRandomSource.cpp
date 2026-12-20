#include "session/DeviceRandomSource.hpp"


DeviceRandomSource::DeviceRandomSource() :
  _engine(std::random_device()())
{
}

int DeviceRandomSource::below(int bound) {
  return std::uniform_int_distribution<int>(0, bound - 1)(_engine);
}
