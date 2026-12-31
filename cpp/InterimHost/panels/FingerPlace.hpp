#ifndef FingerPlace_hpp
#define FingerPlace_hpp

#include "panels/PageRect.hpp"


class FingerPlace {
private:
  static constexpr double FINGER = 44;

public:
  static PageRect around(const PageRect& rect);

};


#endif
