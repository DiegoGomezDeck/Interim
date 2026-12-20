#ifndef ROSAdapterFake_hpp
#define ROSAdapterFake_hpp

#include "orbit/ROSInterface.hpp"

#include <vector>


class ROSAdapterFake : public ROSInterface {
private:
  static const int NIBBLE = 017;

  std::vector<unsigned short> _commands;

public:
  ROSAdapterFake() :
  _commands()
  {
  }

  const std::vector<unsigned short>& commands() const {
    return _commands;
  }

  void command(unsigned short word) override {
    _commands.push_back(word);
  }

  int statusNibble(int address) const override {
    return address & NIBBLE;
  }

};


#endif
