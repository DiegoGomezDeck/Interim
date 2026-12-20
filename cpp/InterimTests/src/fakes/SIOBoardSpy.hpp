#ifndef SIOBoardSpy_hpp
#define SIOBoardSpy_hpp

#include "cpu/SIOBoard.hpp"


class SIOBoardSpy : public SIOBoard {
private:
  int            _startfs;
  unsigned short _startfBus;

public:
  SIOBoardSpy() :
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

  void startf(unsigned short bus) override {
    _startfs++;
    _startfBus = bus;
  }
};


#endif
