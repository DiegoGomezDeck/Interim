#ifndef PageOverHomeIndicator_hpp
#define PageOverHomeIndicator_hpp

#include "panels/PageRect.hpp"


class PageOverHomeIndicator {
public:
  static PageRect of(const PageRect& bounds, const PageRect& safe, const PageRect& free);

};


#endif
