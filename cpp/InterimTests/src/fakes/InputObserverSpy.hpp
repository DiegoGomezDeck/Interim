#ifndef InputObserverSpy_hpp
#define InputObserverSpy_hpp

#include "input/InputObserver.hpp"


class InputObserverSpy : public InputObserver {
private:
  int _arrivals;

public:
  InputObserverSpy() :
  _arrivals(0)
  {
  }

  int arrivals() const {
    return _arrivals;
  }

  void inputArrived() override {
    _arrivals++;
  }
};


#endif
