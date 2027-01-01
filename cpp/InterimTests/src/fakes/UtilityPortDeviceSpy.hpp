#ifndef UtilityPortDeviceSpy_hpp
#define UtilityPortDeviceSpy_hpp

#include "utilityport/UtilityPortDevice.hpp"

#include <vector>


class UtilityPortDeviceSpy : public UtilityPortDevice {
private:
  std::vector<long long>      _cycles;
  std::vector<unsigned short> _words;
  unsigned short              _inputLines;
  mutable long long           _readCycle;

public:
  UtilityPortDeviceSpy() :
    _cycles(),
    _words(),
    _inputLines(0177777),
    _readCycle(0)
  {
  }

  void drive(unsigned short inputLines) {
    _inputLines = inputLines;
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

  long long readCycle() const {
    return _readCycle;
  }

  unsigned short inputLines(long long cycle) const override {
    _readCycle = cycle;
    return _inputLines;
  }

};


#endif
