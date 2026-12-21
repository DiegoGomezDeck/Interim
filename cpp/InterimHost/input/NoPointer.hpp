#ifndef NoPointer_hpp
#define NoPointer_hpp

#include "input/Pointer.hpp"


class NoPointer : public Pointer {
public:
  void moveTo(int x, int y) override;

  void yieldMouse() override;

};


#endif
