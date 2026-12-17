#ifndef IOAreaFake_hpp
#define IOAreaFake_hpp

#include "memory/IOArea.hpp"

#include <map>


class IOAreaFake : public IOArea {
private:
  std::map<int, unsigned short> _words;

public:
  IOAreaFake() :
  _words()
  {
  }

  unsigned short read(int address) const override {
    const std::map<int, unsigned short>::const_iterator found = _words.find(address);
    return found == _words.end() ? 0 : found->second;
  }

  void write(int address, unsigned short word) override {
    _words[address] = word;
  }
};


#endif
