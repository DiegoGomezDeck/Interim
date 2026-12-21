#ifndef RoomLockSpy_hpp
#define RoomLockSpy_hpp

#include "room/RoomLock.hpp"


class RoomLockSpy : public RoomLock {
private:
  bool _locked;
  int  _locks;

public:
  RoomLockSpy() :
    _locked(false),
    _locks(0)
  {
  }

  void lock() override {
    _locked = true;
    _locks++;
  }

  void unlock() override {
    _locked = false;
  }

  bool isLocked() const {
    return _locked;
  }

  int locks() const {
    return _locks;
  }

};


#endif
