#ifndef MouseLocation_hpp
#define MouseLocation_hpp

#include "memory/MainMemory.hpp"


class MouseLocation {
private:
  static const int MOUSEX = 0424;
  static const int MOUSEY = 0425;

  const MainMemory* const _mainMemory;

public:
  explicit MouseLocation(const MainMemory* mainMemory);

  int x() const;

  int y() const;

};


#endif
