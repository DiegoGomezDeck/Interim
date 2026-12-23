#ifndef PowerOnButtonLayout_hpp
#define PowerOnButtonLayout_hpp

#include "panels/PageRect.hpp"


class PowerOnButtonLayout {
private:
  static constexpr double WIDTH  = 120;
  static constexpr double HEIGHT = 44;

public:
  static PageRect frameIn(const PageRect& screen);

};


#endif
