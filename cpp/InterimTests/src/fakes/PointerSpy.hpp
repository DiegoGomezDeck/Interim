#ifndef PointerSpy_hpp
#define PointerSpy_hpp

#include "input/Pointer.hpp"


class PointerSpy : public Pointer {
private:
  bool _hasMoved;
  bool _hasYielded;

public:
  PointerSpy() :
  _hasMoved(false),
  _hasYielded(false)
  {
  }

  void moveTo(int, int) override {
    _hasMoved = true;
  }

  void yieldMouse() override {
    _hasYielded = true;
  }

  bool hasMoved() const {
    return _hasMoved;
  }

  bool hasYielded() const {
    return _hasYielded;
  }

};


#endif
