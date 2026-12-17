#ifndef EthernetInterfaceSpy_hpp
#define EthernetInterfaceSpy_hpp

#include "cpu/EthernetInterface.hpp"


class EthernetInterfaceSpy : public EthernetInterface {
private:
  const unsigned short _rsnf;
  int                  _startfs;
  unsigned short       _startfBus;

public:
  explicit EthernetInterfaceSpy(unsigned short rsnf) :
  _rsnf(rsnf),
  _startfs(0),
  _startfBus(0)
  {
  }

  int startfs() const {
    return _startfs;
  }

  unsigned short startfBus() const {
    return _startfBus;
  }

  unsigned short rsnf() const override {
    return _rsnf;
  }

  void startf(unsigned short bus) override {
    _startfs++;
    _startfBus = bus;
  }
};


#endif
