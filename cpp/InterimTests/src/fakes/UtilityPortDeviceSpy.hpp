#ifndef UtilityPortDeviceSpy_hpp
#define UtilityPortDeviceSpy_hpp

#include "utilityport/UtilityPortDevice.hpp"

#include <vector>


class UtilityPortDeviceSpy : public UtilityPortDevice {
private:
  std::vector<long long>      _cycles;
  std::vector<unsigned short> _words;

public:
  UtilityPortDeviceSpy() :
    _cycles(),
    _words()
  {
  }

  const std::vector<long long>& cycles() const {
    return _cycles;
  }

  const std::vector<unsigned short>& words() const {
    return _words;
  }

  void outputLatched(long long cycle, unsigned short word) override {
    _cycles.push_back(cycle);
    _words.push_back(word);
  }

};


#endif
