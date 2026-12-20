#ifndef EIPFake_hpp
#define EIPFake_hpp

#include "orbit/EIPInterface.hpp"


class EIPFake : public EIPInterface {
private:
  bool           _slotTake;
  int            _fa;
  unsigned short _data;

public:
  EIPFake() :
  _slotTake(true),
  _fa(0),
  _data(0)
  {
  }

  void setSlotTake(bool slotTake) {
    _slotTake = slotTake;
  }

  void setFA(int fa) {
    _fa = fa;
  }

  bool slotTake() const override {
    return _slotTake;
  }

  int fa() const override {
    return _fa;
  }

  unsigned short outputData() override {
    _data++;
    return _data;
  }

};


#endif
